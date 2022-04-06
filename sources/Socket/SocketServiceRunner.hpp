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
  using WorkGuard = asio::executor_work_guard<asio::io_context::executor_type>;

  io_context socket_context_;
  io_context application_context_;
  shared_ptr<udp::socket> socket_;
  InboxPtr inbox_ = make_shared<Inbox>();
  unique_ptr<SocketService> service_;
  unique_ptr<std::thread> socket_thread_;
  unique_ptr<std::thread> application_thread_;
  WorkGuard application_work_guard_; // stops application_thread_ from returning
                                     // prematurely
  unordered_map<size_t, promise<MessagePtr>> requests_;
  shared_ptr<HaSLL::Logger> logger_;

  void handleResponse(MessagePtr message) {
    auto token_hash = message->getToken()->hash();
    auto request = requests_.find(token_hash);
    if (request != requests_.end()) {
      request->second.set_value(message);
      requests_.erase(request);
      inbox_->pop(message);
    } else {
      logger_->log(SeverityLevel::WARNNING,
                   "Received an orphan upstream response: {} from {}:{}",
                   message->getToken()->hash(), message->getAddressIP(),
                   message->getAddressPort());
      logger_->log(SeverityLevel::DEBUG, "Orphan message {} contains: {}",
                   message->getToken()->hash(), message->toHexString());
    }
  }

  struct RequestHandler {
    RequestHandler(
        SocketServiceInterface::ApplicationCallback application_handler,
        InboxPtr inbox, shared_ptr<HaSLL::Logger> logger, MessagePtr message)
        : handler_(application_handler), inbox_(inbox), logger_(logger),
          message_(message) {
      // asio::post takes complete ownership of this object, so we need to set
      // copies to global resources.
      // I see no way of this object NOT being constructed and destroyed for
      // each handleRequest call
    }

    void operator()() {
      try {
        handler_(message_);
        inbox_->pop(message_);
      } catch (const exception &ex) {
        logger_->log(SeverityLevel::ERROR,
                     "An exception was thrown while dispatching a request to "
                     "the application layer. Exception: {}",
                     ex.what());
      }
    }

  private:
    SocketServiceInterface::ApplicationCallback handler_;
    InboxPtr inbox_;
    shared_ptr<HaSLL::Logger> logger_;
    MessagePtr message_;
  };

  void handleRequest(MessagePtr message) {
    asio::post(application_context_,
               RequestHandler(handler_, inbox_, logger_, move(message)));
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
  SocketServiceRunner(ApplicationCallback handler,
                      std::chrono::milliseconds send_timeout)
      : SocketServiceRunner(handler, send_timeout,
                            udp::endpoint(udp::v4(), 5683)) {}

  SocketServiceRunner(ApplicationCallback handler,
                      std::chrono::milliseconds send_timeout,
                      udp::endpoint socket_endpoint)
      : SocketServiceInterface(handler, send_timeout), socket_context_(),
        application_context_(),
        application_work_guard_(application_context_.get_executor()) {
    try {
      socket_ = make_shared<udp::socket>(socket_context_, socket_endpoint);
      service_ =
          make_unique<SocketService>(socket_,
                                     bind(&SocketServiceRunner::handleIncoming,
                                          this, std::placeholders::_1),
                                     inbox_);

      logger_ = LoggerRepository::getInstance().registerLoger(
          "CoAP::Socket_" + to_string(socket_->local_endpoint().port()) +
          "_Runner");
    } catch (const exception &ex) {
      string error_msg = "Could not create a socket for " +
                         socket_endpoint.address().to_string() + ":" +
                         to_string(socket_endpoint.port()) +
                         " due to an exception: " + ex.what();
      throw runtime_error(error_msg);
    }
  }

  SocketServiceRunner(ApplicationCallback handler,
                      std::chrono::milliseconds send_timeout,
                      const string &address, unsigned int port_id)
      : SocketServiceRunner(handler, send_timeout,
                            udp::endpoint(ip::make_address(address), port_id)) {
  }

  SocketServiceRunner(ApplicationCallback handler,
                      std::chrono::milliseconds send_timeout,
                      bool ip_v6_handler, unsigned int port_id)
      : SocketServiceRunner(
            handler, send_timeout,
            udp::endpoint(selectProtocol(ip_v6_handler), port_id)) {}

  ~SocketServiceRunner() {
    LoggerRepository::getInstance().deregisterLoger(logger_->getName());
  }

  void start() override {
    socket_thread_ = make_unique<std::thread>(
        [&context = socket_context_]() { context.run(); });

    // this thread has potential to become a zombie if application callback
    // hangs
    application_thread_ = make_unique<std::thread>(
        [&context = application_context_]() { context.run(); });
  }

  void stop() override {
    socket_context_.stop();
    socket_->cancel();
    socket_thread_->join();
    socket_->close();
    application_context_.stop();
    application_thread_->join();
  }

  future<MessagePtr> request(MessagePtr message) override {
    if (!message->getToken()) {
      string error_msg =
          toString(message->getHeader()->getMesageType()) + " " +
          toString(message->getHeader()->getCodeType()) + " with Message ID" +
          to_string(message->getHeader()->getMessageID()) + " for " +
          message->getAddressIP() + to_string(message->getAddressPort()) +
          " does not have a Token.";
      auto exception = domain_error(error_msg);
      logger_->log(SeverityLevel::TRACE, "Can not dispatch Message. {}",
                   exception.what());
      throw exception;
    }
    auto token = message->getToken()->hash();

    // Check if request was already dispatched
    if (requests_.find(token) == requests_.end()) {
      logger_->log(SeverityLevel::INFO,
                   "Creating A response future and adding {} Message with ID "
                   "{} and Token {} for {}:{} to the "
                   "list of dispatched requests",
                   toString(message->getHeader()->getCodeType()),
                   message->getHeader()->getMessageID(),
                   message->getToken()->hexify(), message->getAddressIP(),
                   message->getAddressPort());
      promise<MessagePtr> response_promise;
      auto response_future = response_promise.get_future();

      requests_.emplace(token, move(response_promise));

      respond(message);

      return response_future;
    } else {
      auto exception = MessageAlreadyDispatched(message);
      logger_->log(SeverityLevel::WARNNING, "{}", exception.what());
      throw exception;
    }
  }

  void cancelRequest(MessagePtr message) override {
    if (!message->getToken()) {
      string error_msg =
          toString(message->getHeader()->getMesageType()) + " " +
          toString(message->getHeader()->getCodeType()) + " with Message ID" +
          to_string(message->getHeader()->getMessageID()) + " for " +
          message->getAddressIP() + to_string(message->getAddressPort()) +
          " does not have a Token.";
      auto exception = domain_error(error_msg);
      logger_->log(SeverityLevel::TRACE, "Can not cancel Message. {}",
                   exception.what());
      throw exception;
    }
    auto token = message->getToken()->hash();

    logger_->log(SeverityLevel::TRACE,
                 "Searching for {} {} with Token {} and Message ID {} for "
                 "{}:{} in a list of dispatched requests.",
                 toString(message->getHeader()->getMesageType()),
                 toString(message->getHeader()->getCodeType()),
                 message->getToken()->hexify(),
                 message->getHeader()->getMessageID(), message->getAddressIP(),
                 message->getAddressPort());
    auto request = requests_.find(token);
    if (request != requests_.end()) {
      logger_->log(SeverityLevel::TRACE,
                   "Canceling {} {} with Token {} and Message ID {} for {}:{}",
                   toString(message->getHeader()->getMesageType()),
                   toString(message->getHeader()->getCodeType()),
                   message->getToken()->hexify(),
                   message->getHeader()->getMessageID(),
                   message->getAddressIP(), message->getAddressPort());
      // silently drop this request from the request queue
      // if a response to this request is received after it was dropped, the
      // response will be logged as an orphaned response as a WARNING message in
      // the log
      request->second.set_exception(
          make_exception_ptr(RequestCanceled(message)));
      requests_.erase(request);
      logger_->log(SeverityLevel::TRACE,
                   "{} {} with Token {} and Message ID {} for {}:{} canceled. "
                   "Any response for this request will now be orphaned.",
                   toString(message->getHeader()->getMesageType()),
                   toString(message->getHeader()->getCodeType()),
                   message->getToken()->hexify(),
                   message->getHeader()->getMessageID(),
                   message->getAddressIP(), message->getAddressPort());
    } else {
      auto exception = RequestNotFound(message);
      logger_->log(SeverityLevel::ERROR, "Could not cancel request: {}",
                   exception.what());
      throw exception;
    }
  }

  void respond(MessagePtr message) override {
    logger_->log(SeverityLevel::INFO,
                 "Dispatching {} Message with ID "
                 "{} and Token {} for {}:{} as a response",
                 toString(message->getHeader()->getCodeType()),
                 message->getHeader()->getMessageID(),
                 message->getToken()->hexify(), message->getAddressIP(),
                 message->getAddressPort());
    auto bytes_sent = service_->send(message);

    if (bytes_sent.wait_for(delay_) == future_status::timeout) {
      auto exception = FailedToDespatchMessage(message);
      logger_->log(SeverityLevel::ERROR, "{} due to send time-out",
                   exception.what());
      throw exception;
    } else {
      try {
        logger_->log(SeverityLevel::INFO,
                     "Checking if {} Message with ID "
                     "{} and Token {} for {}:{} was sent.",
                     toString(message->getHeader()->getCodeType()),
                     message->getHeader()->getMessageID(),
                     message->getToken()->hexify(), message->getAddressIP(),
                     message->getAddressPort());
        bytes_sent.get();
      } catch (const exception &ex) {
        auto exception = FailedToDespatchMessage(message, ex);
        logger_->log(SeverityLevel::ERROR, "{}", exception.what());
        throw exception;
      }
    }
  }
  string getAddress() override final { return service_->getAddress(); }

  size_t getPort() override final { return service_->getPort(); }
};
} // namespace CoAP

#endif //__COAP_SOCKET_SERVICE_RUNNER_HPP