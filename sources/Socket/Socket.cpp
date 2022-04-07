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

#ifndef ACK_TIMEOUT
// Default Transimssion Timeout as defined by RFC7252 section 4.8, see
// https://datatracker.ietf.org/doc/html/rfc7252#section-4.8
#define ACK_TIMEOUT 2000 // in miliseconds
#endif

namespace CoAP {

MessageAlreadyDispatched::MessageAlreadyDispatched(MessagePtr message)
    : runtime_error(toString(message->getHeader()->getMesageType()) + " " +
                    toString(message->getHeader()->getCodeType()) + " with " +
                    (message->getToken()
                         ? "token: " + message->getToken()->hexify() + " and "
                         : string()) +
                    "id: " + to_string(message->getHeader()->getMessageID()) +
                    " was already dispatched."),
      message_(message) {}

RequestNotFound::RequestNotFound(MessagePtr message)
    : runtime_error(toString(message->getHeader()->getMesageType()) + " " +
                    toString(message->getHeader()->getCodeType()) + " with " +
                    (message->getToken()
                         ? "token: " + message->getToken()->hexify() + " and "
                         : string()) +
                    "id: " + to_string(message->getHeader()->getMessageID()) +
                    " could not be found in the current request queue."),
      message_(message) {}

RequestCanceled::RequestCanceled(MessagePtr message)
    : runtime_error(toString(message->getHeader()->getMesageType()) + " " +
                    toString(message->getHeader()->getCodeType()) + " with " +
                    (message->getToken()
                         ? "token: " + message->getToken()->hexify() + " and "
                         : string()) +
                    "id: " + to_string(message->getHeader()->getMessageID()) +
                    " was canceled by the caller."),
      message_(message) {}

FailedToDespatchMessage::FailedToDespatchMessage(MessagePtr message)
    : runtime_error(
          "Failled to send a " +
          toString(message->getHeader()->getMesageType()) + " " +
          toString(message->getHeader()->getCodeType()) + " Message with ID " +
          to_string(message->getHeader()->getMessageID()) +
          (message->getToken() ? " and Token " + message->getToken()->hexify()
                               : string()) +
          " to " + message->getAddressIP() + ":" +
          to_string(message->getAddressPort())),
      message_(message) {}

FailedToDespatchMessage::FailedToDespatchMessage(MessagePtr message,
                                                 const exception &ex)
    : runtime_error(
          "Failled to send a " +
          toString(message->getHeader()->getMesageType()) + " " +
          toString(message->getHeader()->getCodeType()) + " Message with ID " +
          to_string(message->getHeader()->getMessageID()) +
          (message->getToken() ? " and Token " + message->getToken()->hexify()
                               : string()) +
          " to " + message->getAddressIP() + ":" +
          to_string(message->getAddressPort()) +
          " due to exception: " + ex.what()),
      message_(message) {}

NotARequest::NotARequest(MessagePtr message)
    : logic_error("Given message is not a request"), message_(message) {}

NotANotification::NotANotification(MessagePtr message)
    : logic_error("Given message is not a notification"), message_(message) {}

NotAResponse::NotAResponse(MessagePtr message)
    : logic_error("Given message is not a response"), message_(message) {}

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
          bind(&Socket::handleReceived, this, std::placeholders::_1),
          std::chrono::milliseconds(ACK_TIMEOUT))) {
  addContentTypes();
}

Socket::Socket(ApplicationCallbackPtr application_callback)
    : socket_(make_unique<SocketServiceRunner>(
          *application_callback.get(), std::chrono::milliseconds(ACK_TIMEOUT))),
      application_cb_(move(application_callback)) {
  addContentTypes();
}

Socket::Socket(ApplicationCallbackPtr application_callback,
               std::chrono::milliseconds send_timeout, const string &ip_address,
               unsigned int port_id)
    : Socket(move(application_callback), send_timeout, ip_address.c_str(),
             port_id) {}

Socket::Socket(ApplicationCallbackPtr application_callback,
               std::chrono::milliseconds send_timeout, const char *ip_address,
               unsigned int port_id)
    : socket_(make_unique<SocketServiceRunner>(
          *application_callback.get(), send_timeout, ip_address, port_id)),
      application_cb_(move(application_callback)) {
  addContentTypes();
}

Socket::Socket(std::chrono::milliseconds send_timeout, const string &ip_address,
               unsigned int port_id)
    : Socket(send_timeout, ip_address.c_str(), port_id) {}

Socket::Socket(std::chrono::milliseconds send_timeout, const char *ip_address,
               unsigned int port_id)
    : socket_(make_unique<SocketServiceRunner>(
          bind(&Socket::handleReceived, this, std::placeholders::_1),
          send_timeout, ip_address, port_id)) {
  addContentTypes();
}

Socket::Socket(ApplicationCallbackPtr application_callback,
               const string &ip_address, unsigned int port_id)
    : Socket(move(application_callback), ip_address.c_str(), port_id) {}

Socket::Socket(ApplicationCallbackPtr application_callback,
               const char *ip_address, unsigned int port_id)
    : Socket(move(application_callback), std::chrono::milliseconds(ACK_TIMEOUT),
             ip_address, port_id) {}

Socket::Socket(const string &ip_address, unsigned int port_id)
    : Socket(std::chrono::milliseconds(ACK_TIMEOUT), ip_address, port_id) {}

Socket::Socket(const char *ip_address, unsigned int port_id)
    : Socket(std::chrono::milliseconds(ACK_TIMEOUT), ip_address, port_id) {}

Socket::Socket(ApplicationCallbackPtr application_callback,
               std::chrono::milliseconds send_timeout, bool is_IPv6_socket,
               unsigned int port_id)
    : socket_(make_unique<SocketServiceRunner>(
          *application_callback.get(), send_timeout, is_IPv6_socket, port_id)),
      application_cb_(move(application_callback)) {
  addContentTypes();
}

Socket::Socket(std::chrono::milliseconds send_timeout, bool is_IPv6_socket,
               unsigned int port_id)
    : socket_(make_unique<SocketServiceRunner>(
          bind(&Socket::handleReceived, this, std::placeholders::_1),
          send_timeout, is_IPv6_socket, port_id)) {
  addContentTypes();
}

Socket::Socket(ApplicationCallbackPtr application_callback, bool is_IPv6_socket,
               unsigned int port_id)
    : Socket(move(application_callback), std::chrono::milliseconds(ACK_TIMEOUT),
             is_IPv6_socket, port_id) {}

Socket::Socket(bool is_IPv6_socket, unsigned int port_id)
    : Socket(std::chrono::milliseconds(ACK_TIMEOUT), is_IPv6_socket, port_id) {}

Socket::Socket(const std::string &filepath)
    : Socket(make_unique<SocketServiceInterface::ApplicationCallback>(
                 bind(&Socket::handleReceived, this, std::placeholders::_1)),
             filepath) {}

Socket::Socket(ApplicationCallbackPtr application_callback,
               const std::string &filepath)
    : Socket(move(application_callback), getConfig(filepath)) {}

Socket::Socket(const Configuration &config)
    : Socket(make_unique<SocketServiceInterface::ApplicationCallback>(
                 bind(&Socket::handleReceived, this, std::placeholders::_1)),
             config) {}

Socket::Socket(ApplicationCallbackPtr application_callback,
               const Configuration &config) {
  std::chrono::milliseconds send_timeout;
  if (config.send_timeout_) {
    send_timeout = std::chrono::milliseconds(config.send_timeout_.value());
  } else {
    send_timeout = std::chrono::milliseconds(ACK_TIMEOUT);
  }
  if (config.address_) {
    socket_ = make_unique<SocketServiceRunner>(
        *application_callback, send_timeout, config.address_.value().c_str(),
        config.port_);
  } else {
    socket_ = make_unique<SocketServiceRunner>(
        *application_callback, send_timeout, config.ipv6_, config.port_);
  }

  addContentTypes();
}

Socket::~Socket() {
  socket_.reset();
  application_cb_.reset();
}

void Socket::start() { socket_->start(); }

void Socket::stop() { socket_->stop(); }

future<MessagePtr> Socket::request(MessagePtr message) {
  if (!message) {
    throw invalid_argument("Message argument can not be a nullptr!");
  }
  if (message->getHeader()->getMesageType() == MessageType::CONFIRMABLE) {
    return socket_->request(message);
  } else {
    throw NotARequest(message);
  }
}

void Socket::cancelRequest(MessagePtr message) {
  if (!message) {
    throw invalid_argument("Message argument can not be a nullptr!");
  }
  if (message->getHeader()->getMesageType() == MessageType::CONFIRMABLE) {
    socket_->cancelRequest(message);
  } else {
    throw NotARequest(message);
  }
}

void Socket::respond(MessagePtr message) {
  if (!message) {
    throw invalid_argument("Message argument can not be a nullptr!");
  }
  if (message->getHeader()->getMesageType() != MessageType::CONFIRMABLE) {
    socket_->respond(message);
  } else {
    throw NotAResponse(message);
  }
}

void Socket::notify(MessagePtr message) {
  if (!message) {
    throw invalid_argument("Message argument can not be a nullptr!");
  }
  if (message->getHeader()->getMesageType() == MessageType::NON_CONFIRMABLE) {
    socket_->respond(message);
  } else {
    throw NotANotification(message);
  }
}

string Socket::getAddress() { return socket_->getAddress(); }

size_t Socket::getPort() { return socket_->getPort(); }

void Socket::handleReceived(MessagePtr /*message*/) {
  throw runtime_error(
      "void CoAP::Socket::handleReceived(MessagePtr) is not implemented!");
}

} // namespace CoAP