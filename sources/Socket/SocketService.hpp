#ifndef __COAP_SOCKET_SERVICE_HPP
#define __COAP_SOCKET_SERVICE_HPP

#include "Header.hpp"
#include "Message.hpp"
#include "Option.hpp"
#include "OptionBuilder.hpp"
#include "Payload.hpp"
#include "SocketService.hpp"
#include "SupportedContentFormats.hpp"
#include "Threadsafe_Containers/HashSet.hpp"

#include <asio.hpp>
#include <functional>
#include <memory>
#include <vector>

#define PACKET_SIZE_UPPER_BOUND 65536
#define HEADER_SIZE 4
#define PAYLOAD_MARKER_SIZE 1

using namespace std;
using namespace HaSLL;
using namespace asio;
using asio::ip::udp;

namespace CoAP {

using ReceptionHandler = function<void(MessagePtr)>;
using Inbox = Threadsafe::HashSet<CoAP::Message>;
using InboxPtr = shared_ptr<Inbox>;

vector<uint8_t> extractSubvector(vector<uint8_t> &parent, size_t end_index,
                                 size_t start_index = 0) {
  vector<uint8_t> result;
  if (!parent.empty()) {
    result = vector<uint8_t>(parent.begin() + start_index,
                             parent.begin() + end_index);
    parent.erase(parent.begin() + start_index, parent.begin() + end_index);
  }
  return result;
}

vector<uint8_t> processToken(vector<uint8_t> &udp_datagram,
                             uint8_t token_length) {
  if (!udp_datagram.empty()) {
    if (token_length > 0) {
      return extractSubvector(udp_datagram, token_length);
    }
  }
  return vector<uint8_t>();
}

Options processOptions(vector<uint8_t> &udp_datagram) {
  Options options;
  if (!udp_datagram.empty()) {
    deque<uint8_t> payload(udp_datagram.begin(), udp_datagram.end());

    auto previous = OptionPtr();
    OptionPtr current;
    do {
      try {
        current = build(previous, payload);
        options.emplace(current->getOptionNumber(), current);
        previous = current;
      } catch (PayloadMarkerDetected &exp) {
        payload.erase(payload.begin(), payload.begin() + PAYLOAD_MARKER_SIZE);
        break;
      }
    } while (!payload.empty());
    udp_datagram = vector<uint8_t>(payload.begin(), payload.end());
  }
  return options;
}

PayloadPtr processPayload(vector<uint8_t> &udp_datagram, Options options) {
  if (!udp_datagram.empty()) {
    auto content_format_it = options.find(OptionNumber::CONTENT_FORMAT);
    if (content_format_it != options.end()) {
      auto content_format =
          static_pointer_cast<ContentFormat>(content_format_it->second);
      return make_shared<Payload>(content_format->getIndex(), udp_datagram);
    } else {
      return make_shared<Payload>(
          static_cast<uint16_t>(ContentFormatEncodings::Octet_Stream::index),
          udp_datagram);
    }
  }
  return PayloadPtr();
}

struct SocketService {
  SocketService(shared_ptr<udp::socket> socket,
                ReceptionHandler reception_handler, InboxPtr inbox)
      : socket_(socket), reception_handler_(reception_handler), inbox_(inbox),
        logger_(LoggerRepository::getInstance().registerLoger(
            "CoAP Socket " + to_string(socket_->local_endpoint().port()))) {
    logger_->log(SeverityLevel::INFO, "Opening a {} port on {}",
                 socket_->local_endpoint().port(),
                 socket_->local_endpoint().address().to_string());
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
                 message->getHeader()->getMessageID(),
                 sender_endpoint_.address().to_string(),
                 sender_endpoint_.port());

    auto outgoing_datagram_ = message->toPacket();
    auto bytes_sent = socket_->async_send_to(
        asio::buffer(outgoing_datagram_),
        udp::endpoint(asio::ip::address::from_string(message->getAddressIP()),
                      message->getAddressPort()),
        asio::use_future);

    // tryReceive();

    return move(bytes_sent);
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
            bytes_received =
                0; // make sure it is 0, so nothing is read on an error
          }
          if (bytes_received != 0) {
            handleIncomingMessage(bytes_received);
          }
          tryReceive();
        });
  }

  void handleIncomingMessage(size_t bytes_received) {
    try {
      logger_->log(SeverityLevel::TRACE, "Processing a message from {}:{}",
                   sender_endpoint_.address().to_string(),
                   sender_endpoint_.port());
      // copy incoming bytes into local buffer
      vector<uint8_t> udp_datagram(incoming_datagram_.begin(),
                                   incoming_datagram_.begin() + bytes_received);

      auto header_datagram = extractSubvector(udp_datagram, HEADER_SIZE);
      auto message = make_shared<Message>(
          sender_endpoint_.address().to_string(), sender_endpoint_.port(),
          fromPacket(header_datagram));

      if (!inbox_->exists(*message.get())) {
        *message +=
            processToken(udp_datagram, message->getHeader()->getTokenLength());
        *message += processOptions(udp_datagram);
        *message += processPayload(udp_datagram, message->getOptions());

        inbox_->push(message);
        reception_handler_(move(message));
      } else {
        logger_->log(
            SeverityLevel::TRACE,
            "Received a duplicate datagram {} {} with Message ID {} from {}:{}",
            toString(message->getHeader()->getMesageType()),
            toString(message->getHeader()->getCodeType()),
            message->getHeader()->getMessageID(),
            sender_endpoint_.address().to_string(), sender_endpoint_.port());
      }
    } catch (bad_alloc &ex) {
      logger_->log(SeverityLevel::ERROR,
                   "Failled to copy incoming datagram into local buffer: {}",
                   ex.what());
    } catch (domain_error &ex) {
      logger_->log(
          SeverityLevel::ERROR,
          "Received a domain error when processing datagram from {}:{}. {}",
          sender_endpoint_.address().to_string(), sender_endpoint_.port(),
          ex.what());
    } catch (exception &ex) {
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
  shared_ptr<Logger> logger_;
};
} // namespace CoAP

#endif //__COAP_SOCKET_SERVICE_HPP