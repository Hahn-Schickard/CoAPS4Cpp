#ifndef __COAP_SOCKET_SERVICE_HPP
#define __COAP_SOCKET_SERVICE_HPP

#define ASIO_NO_DEPRECATED

#include "MessageDecoder.hpp"

#include "Threadsafe_Containers/HashSet.hpp"

#include <asio.hpp>
#include <functional>
#include <memory>
#include <vector>

using namespace std;
using namespace HaSLL;
using namespace asio;
using asio::ip::udp;

namespace CoAP {
static constexpr auto PACKET_SIZE_UPPER_BOUND = 65536;

using ReceptionHandler = function<void(MessagePtr)>;
using Inbox = Threadsafe::HashSet<CoAP::Message>;
using InboxPtr = shared_ptr<Inbox>;

struct SocketService {
  SocketService(shared_ptr<udp::socket> socket,
                ReceptionHandler reception_handler, InboxPtr inbox)
      : socket_(socket), reception_handler_(reception_handler), inbox_(inbox),
        logger_(LoggerRepository::getInstance().registerLoger(
            "CoAP::Socket::" + to_string(socket_->local_endpoint().port()))) {
    logger_->log(SeverityLevel::INFO, "Opening a {} port on {}",
                 socket_->local_endpoint().port(),
                 socket_->local_endpoint().address().to_string());
    decoder_ = make_unique<MessageDecoder>(
        to_string(socket_->local_endpoint().port()));
    tryReceive(); // Queue up initial async operation so io_context has
                  // something to run
  }

  ~SocketService() {
    LoggerRepository::getInstance().deregisterLoger(logger_->getName());
  }

  future<size_t> send(MessagePtr message) {
    logger_->log(SeverityLevel::TRACE,
                 "Prepearing to send a {} Message with ID {} to {}:{}",
                 toString(message->getHeader()->getCodeType()),
                 message->getHeader()->getMessageID(), message->getAddressIP(),
                 message->getAddressPort());
    try {
      auto endpoint =
          udp::endpoint(asio::ip::make_address(message->getAddressIP()),
                        message->getAddressPort());
      logger_->log(SeverityLevel::TRACE,
                   "Assigned an Endpoint for {} Message with ID {} to {}:{} ",
                   toString(message->getHeader()->getCodeType()),
                   message->getHeader()->getMessageID(),
                   message->getAddressIP(), message->getAddressPort());
      const auto outgoing_datagram = message->toPacket();
      logger_->log(SeverityLevel::TRACE,
                   "Created UDP Packet for {} Message with ID {} to {}:{}",
                   toString(message->getHeader()->getCodeType()),
                   message->getHeader()->getMessageID(),
                   message->getAddressIP(), message->getAddressPort());
      auto buffer = asio::buffer(outgoing_datagram);
      logger_->log(
          SeverityLevel::TRACE,
          "Assigned a Buffer for UDP Packet for {} Message with ID {} to {}:{}",
          toString(message->getHeader()->getCodeType()),
          message->getHeader()->getMessageID(), message->getAddressIP(),
          message->getAddressPort());
      auto bytes_sent =
          socket_->async_send_to(buffer, endpoint, asio::use_future);
      logger_->log(
          SeverityLevel::TRACE,
          "Queued up an async send command for {} Message with ID {} to {}:{}",
          toString(message->getHeader()->getCodeType()),
          message->getHeader()->getMessageID(), message->getAddressIP(),
          message->getAddressPort());
      return bytes_sent;
    } catch (const exception &ex) {
      string error_msg =
          "Could not send " + toString(message->getHeader()->getCodeType()) +
          " Message with ID " +
          to_string(message->getHeader()->getMessageID()) + " to " +
          message->getAddressIP() + ":" + to_string(message->getAddressPort()) +
          " due to "
          "an exception: " +
          ex.what();
      logger_->log(SeverityLevel::ERROR, error_msg);
      throw runtime_error(error_msg);
    }
  }

  string getAddress() {
    return socket_->local_endpoint().address().to_string();
  }

  size_t getPort() { return socket_->local_endpoint().port(); }

private:
  void tryReceive() {
    socket_->async_receive_from(
        asio::buffer(incoming_datagram_), sender_endpoint_,
        [this](error_code error, size_t bytes_received) {
          if (error) {
            logger_->log(SeverityLevel::ERROR,
                         "Received an error while trying to receive a message. "
                         "Error Code {}:{}",
                         error.value(), error.message());
            bytes_received = 0; // set to 0, so nothing is read on an error
          }
          if (bytes_received != 0) {
            handleIncomingMessage(bytes_received);
          }
          tryReceive();
        });
  }

  void handleIncomingMessage(size_t bytes_received) {
    auto sender_ip = sender_endpoint_.address().to_string();
    auto sender_port = sender_endpoint_.port();
    try {
      logger_->log(SeverityLevel::TRACE,
                   "Processing a message from {}:{} of {} bytes", sender_ip,
                   sender_port, bytes_received);
      // copy incoming bytes into local buffer
      vector<uint8_t> udp_datagram(incoming_datagram_.begin(),
                                   incoming_datagram_.begin() + bytes_received);
      auto header = decoder_->decodeHeader(udp_datagram);
      // calculate a Message hash to check if it was already received
      if (!inbox_->exists(Message(sender_ip, sender_port, header))) {
        auto message = decoder_->decodeMessage(header, sender_ip, sender_port,
                                               udp_datagram);
        inbox_->push(message);
        reception_handler_(move(message));
      } else {
        logger_->log(
            SeverityLevel::TRACE,
            "Received a duplicate datagram {} {} with Message ID {} from {}:{}",
            toString(header->getMesageType()), toString(header->getCodeType()),
            header->getMessageID(), sender_ip, sender_port);
      }
    } catch (bad_alloc &ex) {
      logger_->log(SeverityLevel::ERROR,
                   "Failled to copy incoming datagram into local buffer: {}",
                   ex.what());
    } catch (domain_error &ex) {
      logger_->log(
          SeverityLevel::ERROR,
          "Received a domain error when processing datagram from {}:{}. {}",
          sender_ip, sender_port, ex.what());
    } catch (const exception &ex) {
      logger_->log(SeverityLevel::CRITICAL,
                   "Received an unhandled exception while receiving a message. "
                   "Exception: {}",
                   ex.what());
    }
  }

  shared_ptr<udp::socket> socket_;
  ReceptionHandler reception_handler_;
  InboxPtr inbox_;
  array<uint8_t, PACKET_SIZE_UPPER_BOUND> incoming_datagram_;
  vector<uint8_t> outgoing_datagram_;
  udp::endpoint sender_endpoint_;
  unique_ptr<MessageDecoder> decoder_;
  shared_ptr<Logger> logger_;
};
} // namespace CoAP

#endif //__COAP_SOCKET_SERVICE_HPP