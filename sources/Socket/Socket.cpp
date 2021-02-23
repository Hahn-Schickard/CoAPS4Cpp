#include "LoggerRepository.hpp"
#include "Message.hpp"
#include "Socket.hpp"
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

Socket::Socket()
    : socket_(make_unique<SocketServiceRunner>(inbox_)),
      logger_(LoggerRepository::getInstance().registerTypedLoger(this)) {
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::PlainText>();
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::CoRE_Link>();
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::Octet_Stream>();
}

Socket::Socket(const string &ip_address, unsigned int port_id) : Socket() {
  socket_ = make_unique<SocketServiceRunner>(ip_address, port_id, inbox_);
}

Socket::Socket(bool is_IPv6_socket, unsigned int port_id) : Socket() {
  socket_ = make_unique<SocketServiceRunner>(is_IPv6_socket, port_id, inbox_);
};

void Socket::start() { socket_->start(); }

void Socket::stop() { socket_->stop(); }

InboxPtr Socket::getInbox() { return inbox_ptr_; }

future<size_t> Socket::send(MessagePtr message) {
  return move(socket_->send(message));
}
} // namespace CoAP