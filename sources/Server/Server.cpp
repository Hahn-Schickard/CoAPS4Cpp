#include "Server.hpp"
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

Server::Server()
    : socket_(make_unique<SocketServiceRunner>(inbox_, outbox_)),
      logger_(LoggerRepository::getInstance().registerTypedLoger(this)) {
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::PlainText>();
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::CoRE_Link>();
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::Octet_Stream>();
}

Server::Server(const string &ip_address, unsigned int port_id)
    : socket_(make_unique<SocketServiceRunner>(ip_address, port_id, inbox_,
                                               outbox_)),
      logger_(LoggerRepository::getInstance().registerTypedLoger(this)) {}

Server::Server(bool is_IPv6_socket, unsigned int port_id)
    : socket_(make_unique<SocketServiceRunner>(is_IPv6_socket, port_id, inbox_,
                                               outbox_)),
      logger_(LoggerRepository::getInstance().registerTypedLoger(this)){};

void Server::start() { socket_->start(); }

void Server::stop() { socket_->stop(); }

InboxPtr Server::getInbox() { return inbox_; }

future<void> Server::setOutgoingMessage(const Message &message) {
  return outbox_->push(message);
}
} // namespace CoAP