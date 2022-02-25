#ifndef __COAP_SOCKET_SERVICE_HPP
#define __COAP_SOCKET_SERVICE_HPP

#include "Accept.hpp"
#include "ContentFormat.hpp"
#include "ETag.hpp"
#include "Header.hpp"
#include "IfMatch.hpp"
#include "IfNoneMatch.hpp"
#include "LocationPath.hpp"
#include "LocationQuery.hpp"
#include "MaxAge.hpp"
#include "Message.hpp"
#include "Option.hpp"
#include "Payload.hpp"
#include "ProxyScheme.hpp"
#include "ProxyUri.hpp"
#include "Size1.hpp"
#include "SocketService.hpp"
#include "SupportedContentFormats.hpp"
#include "UriHost.hpp"
#include "UriPath.hpp"
#include "UriPort.hpp"
#include "UriQuery.hpp"

#include "HSCUL/ByteArray.hpp"
#include "HSCUL/String.hpp"
#include "Threadsafe_Containers/HashSet.hpp"

#define ASIO_NO_DEPRECATED

#include <asio.hpp>
#include <functional>
#include <memory>
#include <vector>

using namespace std;
using namespace HaSLL;
using namespace HSCUL;
using namespace asio;
using asio::ip::udp;

namespace CoAP {
static constexpr auto PACKET_SIZE_UPPER_BOUND = 65536;
static constexpr auto HEADER_SIZE = 4;
static constexpr auto PAYLOAD_MARKER_SIZE = 1;
static constexpr auto PAYLOAD_MARKER = 0xff;
static constexpr auto BYTE_LSB_MASK = 0x0F;
static constexpr auto BYTE_MSB_MASK = 0xF0;
static constexpr auto HEADER_TYPE_MASK = 0x30;
static constexpr auto COAP_VERSION_MASK = 0xC0;
static constexpr auto COAP_VERSION_RIGHT_SHIFT = 6;
static constexpr auto MESSAGE_TYPE_RIGHT_SHIFT = 4;
static constexpr auto MESSAGE_ID_LEFT_SHIFT = 8;

using ReceptionHandler = function<void(MessagePtr)>;
using Inbox = Threadsafe::HashSet<CoAP::Message>;
using InboxPtr = shared_ptr<Inbox>;

struct PayloadMarkerDetected : public exception {
  const char *what() const throw() { return "Payload Marker Detected"; }
};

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

HeaderPtr makeHeader(vector<uint8_t> &udp_datagram) {
  auto header_datagram = extractSubvector(udp_datagram, HEADER_SIZE);

  HeaderPtr result;
  if (!header_datagram.empty()) {
    int coap_ver =
        (COAP_VERSION_MASK & header_datagram[0]) >> COAP_VERSION_RIGHT_SHIFT;
    if ((coap_ver != 1)) {
      string error_msg = "Malformated header: CoAP version " +
                         to_string(coap_ver) + " is not supported.";
      throw Network_IO_Exception(error_msg);
    } else if (header_datagram.size() != HEADER_SIZE) {
      string error_msg =
          "Malformated header: Expected a 4 byte header, received: " +
          to_string(header_datagram.size());
      throw Network_IO_Exception(error_msg);
    }
    auto type = static_cast<MessageType>(
        (HEADER_TYPE_MASK & header_datagram[0]) >> MESSAGE_TYPE_RIGHT_SHIFT);
    auto token_length = BYTE_LSB_MASK & header_datagram[0];
    auto code = static_cast<CodeType>(header_datagram[1]);
    auto message_id =
        (header_datagram[2] << MESSAGE_ID_LEFT_SHIFT) | (header_datagram[3]);
    return make_shared<Header>(type, token_length, code, message_id);
  }
  return result;
}

TokenPtr processToken(vector<uint8_t> &udp_datagram, uint8_t token_length) {
  if (!udp_datagram.empty()) {
    if (token_length > 0) {
      auto token_datagram = extractSubvector(udp_datagram, token_length);
      // extracted datagram MUST be set to Network Byte Order
      return make_shared<Token>(token_datagram);
    }
  }
  return TokenPtr();
}

string makeAsOpaque(deque<uint8_t> bytes, unsigned short length) {
  return string(bytes.begin(), bytes.begin() + length);
}

OptionNumber makeOptionNumber(unsigned int number) {
  switch (number) {
  case 1: {
    return OptionNumber::IF_MATCH;
  }
  case 3: {
    return OptionNumber::URI_HOST;
  }
  case 4: {
    return OptionNumber::ETAG;
  }
  case 5: {
    return OptionNumber::IF_NONE_MATCH;
  }
  case 6: {
    return OptionNumber::OBSERVE;
  }
  case 7: {
    return OptionNumber::URI_PORT;
  }
  case 8: {
    return OptionNumber::LOCATION_PATH;
  }
  case 9: {
    return OptionNumber::OSCORE;
  }
  case 11: {
    return OptionNumber::URI_PATH;
  }
  case 12: {
    return OptionNumber::CONTENT_FORMAT;
  }
  case 14: {
    return OptionNumber::MAX_AGE;
  }
  case 15: {
    return OptionNumber::URI_QUERY;
  }
  case 17: {
    return OptionNumber::ACCEPT;
  }
  case 20: {
    return OptionNumber::LOCATION_QUERY;
  }
  case 23: {
    return OptionNumber::BLOCK_2;
  }
  case 27: {
    return OptionNumber::BLOCK_1;
  }
  case 28: {
    return OptionNumber::SIZE_2;
  }
  case 35: {
    return OptionNumber::PROXY_URI;
  }
  case 39: {
    return OptionNumber::PROXY_SCHEME;
  }
  case 60: {
    return OptionNumber::SIZE_1;
  }
  case 258: {
    return OptionNumber::NO_RESPONSE;
  }
  default: {
    string error_msg = "Received an unhandled CoAP option: " + number;
    throw domain_error(move(error_msg));
  }
  }
}

OptionPtr build(OptionPtr previous, deque<uint8_t> &option) {
  unsigned short delta;
  unsigned short length;
  size_t option_size;
  OptionNumber option_number;

  /* begin new function */
  // option delta decode
  if (!option.empty()) {
    if (option[0] != 0xFF) {
      option_size = 1;

      uint8_t msb = option[0] >> 4;
      switch (msb) {
      case 13: {
        delta = option[1] + 13;
        option_size++;
        break;
      }
      case 14: {
        delta = option[1] + option[2] + 269;
        option_size += 2;
        break;
      }
      case 15: {
        string error_msg = "Malformated CoAP option: Delta set to 0xF, but the "
                           "byte is not equal to 0xFF";
        throw domain_error(move(error_msg));
      }
      default: {
        delta = msb;
        break;
      }
      }

      // option length decode
      uint8_t lsb = option[0] & BYTE_LSB_MASK;
      switch (lsb) {
      case 13: {
        length = option[1] + 13;
        option_size++;
        break;
      }
      case 14: {
        length = option[1] + option[2] + 269;
        option_size += 2;
        break;
      }
      case 15: {
        string error_msg = "Malformated CoAP option: Length is set to 0xF, but "
                           "the byte  is not equal to 0xFF ";
        throw domain_error(move(error_msg));
      }
      default: {
        length = lsb;
        break;
      }
      }
      // return option header
      /* end new function */

      if (previous) {
        option_number = makeOptionNumber(
            delta + static_cast<int>(previous->getOptionNumber()));
      } else {
        option_number = makeOptionNumber(delta);
      }

      OptionPtr result;
      switch (option_number) {
      case OptionNumber::IF_MATCH: {
        vector<uint8_t> option_value(option.begin() + option_size,
                                     option.begin() + option_size + length);
        result = make_shared<IfMatch>(option_value);
        break;
      }
      case OptionNumber::URI_HOST: {
        auto option_value_bytes =
            vector<uint8_t>(option.begin() + option_size,
                            option.begin() + option_size + length);
        auto option_value =
            HSCUL::toString(option_value_bytes, ByteOrder::NetworkByteOrder);
        result = make_shared<UriHost>(option_value);
        break;
      }
      case OptionNumber::ETAG: {
        vector<uint8_t> option_value(option.begin() + option_size,
                                     option.begin() + option_size + length);
        result = make_shared<ETag>(option_value);
        break;
      }
      case OptionNumber::IF_NONE_MATCH: {
        result = make_shared<IfNoneMatch>();
        break;
      }
      case OptionNumber::URI_PORT: {
        vector<uint8_t> option_value(option.begin() + option_size,
                                     option.begin() + option_size + length);
        option_value =
            HSCUL::setByteOrder(option_value, ByteOrder::HostByteOrder);
        result = make_shared<UriPort>(option_value);
        break;
      }
      case OptionNumber::LOCATION_PATH: {
        auto option_value_bytes =
            vector<uint8_t>(option.begin() + option_size,
                            option.begin() + option_size + length);
        auto option_value =
            HSCUL::toString(option_value_bytes, ByteOrder::NetworkByteOrder);
        result = make_shared<LocationPath>(option_value);
        break;
      }
      case OptionNumber::URI_PATH: {
        auto option_value_bytes =
            vector<uint8_t>(option.begin() + option_size,
                            option.begin() + option_size + length);
        auto option_value =
            HSCUL::toString(option_value_bytes, ByteOrder::NetworkByteOrder);
        result = make_shared<UriPath>(option_value);
        break;
      }
      case OptionNumber::CONTENT_FORMAT: {
        vector<uint8_t> option_value(option.begin() + option_size,
                                     option.begin() + option_size + length);
        option_value =
            HSCUL::setByteOrder(option_value, ByteOrder::HostByteOrder);
        result = make_shared<ContentFormat>(option_value);
        break;
      }
      case OptionNumber::MAX_AGE: {
        vector<uint8_t> option_value(option.begin() + option_size,
                                     option.begin() + option_size + length);
        result = make_shared<MaxAge>(option_value);
        break;
      }
      case OptionNumber::URI_QUERY: {
        auto option_value_bytes =
            vector<uint8_t>(option.begin() + option_size,
                            option.begin() + option_size + length);
        auto option_value =
            HSCUL::toString(option_value_bytes, ByteOrder::NetworkByteOrder);
        result = make_shared<UriQuery>(option_value);
        break;
      }
      case OptionNumber::ACCEPT: {
        vector<uint8_t> option_value(option.begin() + option_size,
                                     option.begin() + option_size + length);
        option_value =
            HSCUL::setByteOrder(option_value, ByteOrder::HostByteOrder);
        result = make_shared<Accept>(option_value);
        break;
      }
      case OptionNumber::LOCATION_QUERY: {
        auto option_value_bytes =
            vector<uint8_t>(option.begin() + option_size,
                            option.begin() + option_size + length);
        auto option_value =
            HSCUL::toString(option_value_bytes, ByteOrder::NetworkByteOrder);
        result = make_shared<LocationQuery>(option_value);
        break;
      }
      case OptionNumber::PROXY_URI: {
        auto option_value_bytes =
            vector<uint8_t>(option.begin() + option_size,
                            option.begin() + option_size + length);
        auto option_value =
            HSCUL::toString(option_value_bytes, ByteOrder::NetworkByteOrder);
        result = make_shared<ProxyUri>(option_value);
        break;
      }
      case OptionNumber::PROXY_SCHEME: {
        auto option_value_bytes =
            vector<uint8_t>(option.begin() + option_size,
                            option.begin() + option_size + length);
        auto option_value =
            HSCUL::toString(option_value_bytes, ByteOrder::NetworkByteOrder);
        result = make_shared<ProxyScheme>(option_value);
        break;
      }
      case OptionNumber::SIZE_1: {
        vector<uint8_t> option_value(option.begin() + option_size,
                                     option.begin() + option_size + length);
        option_value =
            HSCUL::setByteOrder(option_value, ByteOrder::HostByteOrder);
        result = make_shared<Size1>(option_value);
        break;
      }
      case OptionNumber::RESERVED:
      default: {
        throw runtime_error("Option number was not set");
      }
      }
      option.erase(option.begin(),
                   option.begin() + option_size + result->size());
      return result;
    } else {
      throw PayloadMarkerDetected();
    }
  } else {
    return OptionPtr();
  }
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
      return make_shared<Payload>(
          content_format->getIndex(), udp_datagram,
          false); // extraced payload datagram MUST be set to Network Byte Order
    } else {
      return make_shared<Payload>(
          static_cast<uint16_t>(ContentFormatEncodings::Octet_Stream::index),
          udp_datagram,
          false); // extraced payload datagram MUST be set to Network Byte Order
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
    const auto outgoing_datagram = message->toPacket();
    auto buffer = asio::buffer(outgoing_datagram);
    auto bytes_sent = socket_->async_send_to(
        buffer,
        udp::endpoint(asio::ip::make_address(message->getAddressIP()),
                      message->getAddressPort()),
        asio::use_future);
    return bytes_sent;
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
      auto header = makeHeader(udp_datagram);
      // calculate a Message hash to check if it was already received
      if (!inbox_->exists(Message(sender_ip, sender_port, header))) {
        auto token = processToken(udp_datagram, header->getTokenLength());
        auto options = processOptions(udp_datagram);
        auto payload = processPayload(udp_datagram, options);
        auto message = make_shared<Message>(sender_ip, sender_port, token,
                                            header, options, payload);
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