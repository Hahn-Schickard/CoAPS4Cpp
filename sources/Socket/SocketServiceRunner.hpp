#ifndef __COAP_SOCKET_SERVICE_RUNNER_HPP
#define __COAP_SOCKET_SERVICE_RUNNER_HPP

#include "LoggerRepository.hpp"
#include "Socket.hpp"
#include "SocketService.hpp"

#include <asio.hpp>
#include <memory>
#include <unordered_map>

using namespace std;
using namespace asio;
using asio::ip::udp;

namespace CoAP {

udp selectProtocol(bool ip_v6) {
  if (ip_v6) {
    return asio::ip::udp::v6();
  } else {
    return asio::ip::udp::v4();
  }
}

class SocketServiceRunner : public SocketServiceInterface {
  io_context io_context_;
  shared_ptr<udp::socket> socket_;
  unique_ptr<SocketService> service_;
  unique_ptr<std::thread> task_runner_thread_;
  unordered_map<size_t, promise<MessagePtr>> requests_;
  std::shared_ptr<HaSLL::Logger> logger_;

  void handleResponse(MessagePtr message) {
    auto request = requests_.find(message->getTokenHash());
    if (request != requests_.end()) {
      request->second.set_value(message);
      requests_.erase(request);
    } else {
      logger_->log(SeverityLevel::WARNNING,
                   "Received an orphan upstream response: {} from {}:{}",
                   message->getTokenHash(), message->getAddressIP(),
                   message->getAddressPort());
      logger_->log(SeverityLevel::DEBUG, "Orphan message {} contains: {}",
                   message->getTokenHash(), message->toHexString());
    }
  }

  struct RequestHandler {
    RequestHandler(SocketServiceInterface::ReceptionHandler handler,
                   std::shared_ptr<HaSLL::Logger> logger, MessagePtr message)
        : handler_(handler), logger_(logger), message_(message) {}

    void operator()() {
      try {
        handler_(move(message_));
      } catch (exception &ex) {
        logger_->log(SeverityLevel::ERROR,
                     "An exception was thrown while dispatching a request to "
                     "the application layer. Exception: {}",
                     ex.what());
      }
    }

  private:
    SocketServiceInterface::ReceptionHandler handler_;
    std::shared_ptr<HaSLL::Logger> logger_;
    MessagePtr message_;
  };

  void handleRequest(MessagePtr message) {
    // we could run out of available threads like this...
    std::thread(RequestHandler(handler_, logger_, move(message))).detach();
  }

  void handleIncoming(MessagePtr message) {
    auto message_type = message->getHeader()->getMesageType();
    if (message_type == MessageType::ACKNOWLEDGMENT ||
        message_type == MessageType::RESET) {
      handleResponse(move(message));
    } else {
      handleRequest(move(message));
    }
  }

public:
  SocketServiceRunner(ReceptionHandler handler)
      : SocketServiceRunner(handler, udp::endpoint(udp::v4(), 5683)) {}

  SocketServiceRunner(ReceptionHandler handler, udp::endpoint socket_endpoint)
      : SocketServiceInterface(handler), io_context_(),
        socket_(make_shared<udp::socket>(io_context_, socket_endpoint)),
        service_(make_unique<SocketService>(
            socket_, bind(&SocketServiceRunner::handleIncoming, this,
                          std::placeholders::_1))),
        logger_(LoggerRepository::getInstance().registerLoger(
            "CoAP Socket " + to_string(socket_->local_endpoint().port()) +
            " Runner")) {}

  SocketServiceRunner(ReceptionHandler handler, const string &address,
                      unsigned int port_id)
      : SocketServiceRunner(handler,
                            udp::endpoint(ip::make_address(address), port_id)) {
  }

  SocketServiceRunner(ReceptionHandler handler, bool ip_v6_handler,
                      unsigned int port_id)
      : SocketServiceRunner(
            handler, udp::endpoint(selectProtocol(ip_v6_handler), port_id)) {}

  void start() override {
    task_runner_thread_ = make_unique<std::thread>([this]() {
      // run() method can throw an exception, let it propogate to application
      // layer
      io_context_.run();
    });
  }

  void stop() override {
    io_context_.stop();
    socket_->cancel();
    task_runner_thread_->join();
    socket_->close();
  }

  future<MessagePtr> request(MessagePtr message) {
    if (message->getToken().empty()) {
      message->generateToken();
    }
    auto token = message->getTokenHash();

    // Check if request was already dispatched
    if (requests_.find(token) == requests_.end()) {
      promise<MessagePtr> response_promise;
      auto response_future = response_promise.get_future();

      requests_.emplace(token, move(response_promise));

      service_->send(message).get();

      return move(response_future);
    } else {
      throw MessageAlreadyDispatched(message);
    }
  }

  void respond(MessagePtr message) override { service_->send(message); }
};
} // namespace CoAP

#endif //__COAP_SOCKET_SERVICE_RUNNER_HPP