#ifndef __COAP_SOCKET_SERVICE_RUNNER_HPP
#define __COAP_SOCKET_SERVICE_RUNNER_HPP

#include "Server.hpp"
#include "SocketService.hpp"

#include <asio.hpp>
#include <memory>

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

class SocketServiceRunner : public SocketInterface {
  io_context io_context_;
  shared_ptr<udp::socket> socket_;
  unique_ptr<SocketService> service_;
  unique_ptr<std::thread> task_runner_thread_;

public:
  SocketServiceRunner(InboxPtr incominng_messages, OutboxPtr outgoing_messages)
      : SocketServiceRunner(udp::endpoint(udp::v4(), 5683), incominng_messages,
                            outgoing_messages) {}

  SocketServiceRunner(udp::endpoint socket_endpoint,
                      InboxPtr incominng_messages, OutboxPtr outgoing_messages)
      : io_context_(),
        socket_(make_shared<udp::socket>(io_context_, socket_endpoint)),
        service_(make_unique<SocketService>(socket_, incominng_messages,
                                            outgoing_messages)) {}

  SocketServiceRunner(const string &address, unsigned int port_id,
                      InboxPtr incominng_messages, OutboxPtr outgoing_messages)
      : SocketServiceRunner(udp::endpoint(ip::make_address(address), port_id),
                            incominng_messages, outgoing_messages) {}

  SocketServiceRunner(bool ip_v6_handler, unsigned int port_id,
                      InboxPtr incominng_messages, OutboxPtr outgoing_messages)
      : SocketServiceRunner(
            udp::endpoint(selectProtocol(ip_v6_handler), port_id),
            incominng_messages, outgoing_messages) {}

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
};
} // namespace CoAP

#endif //__COAP_SOCKET_SERVICE_RUNNER_HPP