#include "Socket.hpp"
#include "Message.hpp"
#include "SocketServiceRunner.hpp"
#include "SupportedContentFormats.hpp"

#include <array>
#include <asio.hpp>
#include <memory>
#include <string>
#include <vector>

using namespace std;
using namespace HaSLL;
using namespace asio;
using asio::ip::udp;

namespace CoAP {

MessageAlreadyDispatched::MessageAlreadyDispatched(MessagePtr message)
    : runtime_error("Message was already dispatched"), message_(message) {}

void addContentTypes() {
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::PlainText>();
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::CoRE_Link>();
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::Octet_Stream>();
}

Socket::Socket()
    : socket_(make_unique<SocketServiceRunner>(
          bind(&Socket::handleReceived, this, std::placeholders::_1))) {
  addContentTypes();
}

Socket::Socket(const string &ip_address, unsigned int port_id)
    : socket_(make_unique<SocketServiceRunner>(
          bind(&Socket::handleReceived, this, std::placeholders::_1),
          ip_address, port_id)) {
  addContentTypes();
}

Socket::Socket(bool is_IPv6_socket, unsigned int port_id)
    : socket_(make_unique<SocketServiceRunner>(
          bind(&Socket::handleReceived, this, std::placeholders::_1),
          is_IPv6_socket, port_id)) {
  addContentTypes();
};

void Socket::start() { socket_->start(); }

void Socket::stop() { socket_->stop(); }

std::future<MessagePtr> Socket::request(MessagePtr message) {
  return socket_->request(message);
}

void Socket::respond(MessagePtr message) { socket_->respond(message); }

void Socket::handleReceived(MessagePtr /*message*/) {
  throw runtime_error(
      "void CoAP::Socket::handleReceived(MessagePtr) is not implemented!");
}

} // namespace CoAP