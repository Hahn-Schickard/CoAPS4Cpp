#include "Socket.hpp"
#include "LoggerRepository.hpp"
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

void addContentTypes() {
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::PlainText>();
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::CoRE_Link>();
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::Octet_Stream>();
}

// For some reason, implementing a propper default ctor leads to malformated
// FIFO buffer, which leads to seg faults when checking message hash. This is a
// workaround and I hate it, but I do not have enought time or will to diagnoze
// this issue. Sometimes good enought is the only viable solution...
Socket::Socket()
    : socket_(make_unique<SocketServiceRunner>(inbox_)),
      logger_(LoggerRepository::getInstance().registerTypedLoger(this)) {
  addContentTypes();
}

Socket::Socket(const string &ip_address, unsigned int port_id)
    : socket_(make_unique<SocketServiceRunner>(ip_address, port_id, inbox_)),
      logger_(LoggerRepository::getInstance().registerTypedLoger(this)) {
  addContentTypes();
}

Socket::Socket(bool is_IPv6_socket, unsigned int port_id)
    : socket_(
          make_unique<SocketServiceRunner>(is_IPv6_socket, port_id, inbox_)),
      logger_(LoggerRepository::getInstance().registerTypedLoger(this)) {
  addContentTypes();
};

void Socket::start() { socket_->start(); }

void Socket::stop() { socket_->stop(); }

InboxPtr Socket::getInbox() { return inbox_ptr_; }

future<size_t> Socket::send(MessagePtr message) {
  return move(socket_->send(message));
}
} // namespace CoAP