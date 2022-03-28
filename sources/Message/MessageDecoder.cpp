
#include "MessageDecoder.hpp"

#include "SupportedContentFormats.hpp"
// Options
#include "Accept.hpp"
#include "ContentFormat.hpp"
#include "ETag.hpp"
#include "Header.hpp"
#include "IfMatch.hpp"
#include "IfNoneMatch.hpp"
#include "LocationPath.hpp"
#include "LocationQuery.hpp"
#include "MaxAge.hpp"
#include "Observe.hpp"
#include "ProxyScheme.hpp"
#include "ProxyUri.hpp"
#include "Size1.hpp"
#include "UriHost.hpp"
#include "UriPath.hpp"
#include "UriPort.hpp"
#include "UriQuery.hpp"

#include "HSCUL/ByteArray.hpp"
#include "HSCUL/String.hpp"
#include "LoggerRepository.hpp"

#include <deque>

using namespace std;
using namespace HSCUL;
using namespace HaSLL;

namespace CoAP {

static constexpr auto HEADER_SIZE = 4;
static constexpr auto PAYLOAD_MARKER_SIZE = 1;
static constexpr auto PAYLOAD_MARKER = 0xFF;
static constexpr auto BYTE_LSB_MASK = 0x0F;
static constexpr auto HEADER_TYPE_MASK = 0x30;
static constexpr auto COAP_VERSION_MASK = 0xC0;
static constexpr auto COAP_VERSION_RIGHT_SHIFT = 6;
static constexpr auto MESSAGE_TYPE_RIGHT_SHIFT = 4;
static constexpr auto MESSAGE_ID_LEFT_SHIFT = 8;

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

MessageDecoder::MessageDecoder(string socket_name)
    : logger_(LoggerRepository::getInstance().registerLoger(
          "CoAP::Socket::" + socket_name + "::UDP_MessageDecoder")) {}

MessageDecoder::~MessageDecoder() {
  LoggerRepository::getInstance().deregisterLoger(logger_->getName());
}

HeaderPtr MessageDecoder::decodeHeader(vector<uint8_t> &udp_datagram) {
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
  } else {
    logger_->log(
        SeverityLevel::WARNNING,
        "Failed to exctract header from UDP datagram. UDP Datagram is empty.");
  }
  return result;
}

MessagePtr MessageDecoder::decodeMessage(HeaderPtr header,
                                         string sender_address,
                                         size_t sender_port,
                                         vector<uint8_t> &udp_datagram) {
  logger_->log(
      SeverityLevel::TRACE, "Decoding message {} {} {} from {}:{}",
      to_string(header->getMessageID()), toString(header->getMesageType()),
      toString(header->getCodeType()), sender_address, to_string(sender_port));
  auto token = decodeToken(udp_datagram, header->getTokenLength());
  auto options = decodeOptions(udp_datagram);
  auto payload = decodePayload(udp_datagram, options);
  return make_shared<Message>(sender_address, sender_port, token, header,
                              options, payload);
}

TokenPtr MessageDecoder::decodeToken(vector<uint8_t> &udp_datagram,
                                     uint8_t token_length) {
  if (!udp_datagram.empty()) {
    if (token_length > 0) {
      logger_->log(SeverityLevel::TRACE,
                   "Extracting {} bytes from UDP datagram", token_length);
      auto token_datagram = extractSubvector(udp_datagram, token_length);
      logger_->log(SeverityLevel::TRACE, "Building CoAP::Token from {} bytes",
                   ("{" + hexify(token_datagram, false, ",") + "}"));
      // extracted datagram MUST be set to Network Byte Order
      return make_shared<Token>(token_datagram);
    } else {
      logger_->log(SeverityLevel::TRACE,
                   "Token size is 0. Defaulting to a zero-sized Token.");
    }
  } else {
    logger_->log(SeverityLevel::TRACE,
                 "Could not extract Token from UDP datagram. UDP datagram is "
                 "empty. Assigning zero sized Token");
  }
  return make_shared<Token>(Token::TokenSize::_0);
}

struct PayloadMarkerDetected : public exception {
  const char *what() const throw() { return "Payload Marker Detected"; }
};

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

static constexpr auto BYTE_LONG = 13;
static constexpr auto SHORT_LONG = 14;
static constexpr auto RESERVED = 15;
static constexpr auto BYTE_LONG_OFFSET = 13;
static constexpr auto SHORT_LONG_OFFSET = 269;

struct OptionHeader {
  unsigned short delta;
  unsigned short value_length;
  size_t size;

  OptionHeader(deque<uint8_t> datagram) {
    if (datagram[0] != PAYLOAD_MARKER) {
      size = 1;
      // allocate local copy so decodeField can remove extended fields
      auto buffer = deque<uint8_t>(datagram);

      uint8_t msb = datagram[0] >> 4;
      delta = decodeField(msb, buffer);

      uint8_t lsb = datagram[0] & BYTE_LSB_MASK;
      value_length = decodeField(lsb, buffer);
    } else {
      throw PayloadMarkerDetected();
    }
  }

  unsigned short decodeField(uint8_t field, deque<uint8_t> &datagram) {
    unsigned short field_value;
    switch (field) {
    case BYTE_LONG: {
      field_value = datagram[1] + BYTE_LONG_OFFSET;
      datagram.erase(datagram.begin() + 1);
      size++;
      break;
    }
    case SHORT_LONG: {
      field_value = datagram[1] + datagram[2] + SHORT_LONG_OFFSET;
      datagram.erase(datagram.begin() + 1, datagram.begin() + 2);
      size += 2;
      break;
    }
    case RESERVED: {
      string error_msg = "Malformated CoAP option: Delta set to 0xF, but the "
                         "byte is not equal to 0xFF";
      throw domain_error(move(error_msg));
    }
    default: {
      field_value = field;
      break;
    }
    }
    return field_value;
  }
};

using OptionHeaderPtr = shared_ptr<OptionHeader>;

vector<uint8_t> makeOpaque(OptionHeaderPtr header,
                           deque<uint8_t> &udp_datagram) {
  return vector<uint8_t>(udp_datagram.begin() + header->size,
                         udp_datagram.begin() + header->size +
                             header->value_length);
}

string makeString(OptionHeaderPtr header, deque<uint8_t> &udp_datagram) {
  auto opaque = makeOpaque(header, udp_datagram);
  return HSCUL::toString(opaque);
}

vector<uint8_t> makeByteArray(OptionHeaderPtr header,
                              deque<uint8_t> &udp_datagram) {
  auto option_value = makeOpaque(header, udp_datagram);
  return HSCUL::setByteOrder(option_value, ByteOrder::NetworkByteOrder);
}

OptionPtr makeOption(OptionNumber option_number, OptionHeaderPtr header,
                     deque<uint8_t> &udp_datagram) {
  switch (option_number) {
  case OptionNumber::IF_MATCH: {
    auto option_value = makeOpaque(header, udp_datagram);
    return make_shared<IfMatch>(option_value);
  }
  case OptionNumber::URI_HOST: {
    auto option_value = makeString(header, udp_datagram);
    return make_shared<UriHost>(option_value);
  }
  case OptionNumber::ETAG: {
    auto option_value = makeOpaque(header, udp_datagram);
    return make_shared<ETag>(option_value);
  }
  case OptionNumber::IF_NONE_MATCH: {
    return make_shared<IfNoneMatch>();
  }
  case OptionNumber::URI_PORT: {
    auto option_value = makeByteArray(header, udp_datagram);
    return make_shared<UriPort>(option_value);
  }
  case OptionNumber::LOCATION_PATH: {
    auto option_value = makeString(header, udp_datagram);
    return make_shared<LocationPath>(option_value);
  }
  case OptionNumber::URI_PATH: {
    auto option_value = makeString(header, udp_datagram);
    return make_shared<UriPath>(option_value);
  }
  case OptionNumber::CONTENT_FORMAT: {
    auto option_value = makeByteArray(header, udp_datagram);
    return make_shared<ContentFormat>(option_value);
  }
  case OptionNumber::MAX_AGE: {
    auto option_value = makeByteArray(header, udp_datagram);
    return make_shared<MaxAge>(option_value);
  }
  case OptionNumber::OBSERVE: {
    auto option_value = makeByteArray(header, udp_datagram);
    return make_shared<Observe>(option_value);
  }
  case OptionNumber::URI_QUERY: {
    auto option_value = makeString(header, udp_datagram);
    return make_shared<UriQuery>(option_value);
  }
  case OptionNumber::ACCEPT: {
    auto option_value = makeByteArray(header, udp_datagram);
    return make_shared<Accept>(option_value);
  }
  case OptionNumber::LOCATION_QUERY: {
    auto option_value = makeString(header, udp_datagram);
    return make_shared<LocationQuery>(option_value);
  }
  case OptionNumber::PROXY_URI: {
    auto option_value = makeString(header, udp_datagram);
    return make_shared<ProxyUri>(option_value);
  }
  case OptionNumber::PROXY_SCHEME: {
    auto option_value = makeString(header, udp_datagram);
    return make_shared<ProxyScheme>(option_value);
  }
  case OptionNumber::SIZE_1: {
    auto option_value = makeByteArray(header, udp_datagram);
    return make_shared<Size1>(option_value);
  }
  case OptionNumber::RESERVED:
  default: { throw runtime_error("Option number was not set"); }
  }
}

OptionPtr build(OptionPtr previous, deque<uint8_t> &udp_datagram) {
  if (!udp_datagram.empty()) {
    auto header = make_shared<OptionHeader>(udp_datagram);
    OptionNumber option_number;
    if (previous) {
      option_number = makeOptionNumber(
          header->delta + static_cast<int>(previous->getOptionNumber()));
    } else {
      option_number = makeOptionNumber(header->delta);
    }

    auto option = makeOption(option_number, header, udp_datagram);

    auto option_size = header->size + option->size();
    if (option_size <= udp_datagram.size()) {
      udp_datagram.erase(udp_datagram.begin(),
                         udp_datagram.begin() + option_size);
      return option;
    } else {
      string error_msg =
          "Decoded option: " + toString(option_number) +
          " is larger than entire UDP datagram. Decoded option size: " +
          to_string(option_size) +
          " datagram size: " + to_string(udp_datagram.size());
      throw overflow_error(error_msg);
    }
  } else {
    return OptionPtr();
  }
}

Options MessageDecoder::decodeOptions(vector<uint8_t> &udp_datagram) {
  Options options;
  if (!udp_datagram.empty()) {
    logger_->log(SeverityLevel::TRACE, "Begin decoding CoAP Options");
    deque<uint8_t> payload(udp_datagram.begin(), udp_datagram.end());
    auto previous = OptionPtr();
    OptionPtr current;
    do {
      try {
        current = build(previous, payload);
        options.emplace(current->getOptionNumber(), current);
        previous = current;
        logger_->log(
            SeverityLevel::TRACE, "Decoded CoAP Option {} {}",
            toString(current->getOptionNumber()),
            (current->encode().empty() ? "" : current->getValueAsString()));
      } catch (PayloadMarkerDetected &exp) {
        logger_->log(SeverityLevel::TRACE,
                     "Detected payload marker. Stopping CoAP Option decoding.");
        payload.erase(payload.begin(), payload.begin() + PAYLOAD_MARKER_SIZE);
        break;
      }
    } while (!payload.empty());
    logger_->log(SeverityLevel::TRACE, "End of CoAP Options decoding.");
    udp_datagram = vector<uint8_t>(payload.begin(), payload.end());
    if (!udp_datagram.empty()) {
      logger_->log(SeverityLevel::TRACE,
                   "Reassigned remaining {} bytes as UDP datagram.",
                   udp_datagram.size());
    }
  } else {
    logger_->log(SeverityLevel::TRACE,
                 "Could not decode CoAP Options from a given UDP datagram. UDP "
                 "datagram is empty. Assigning an empty map of options.");
  }
  return options;
}

PayloadPtr MessageDecoder::decodePayload(vector<uint8_t> &udp_datagram,
                                         Options options) {
  if (!udp_datagram.empty()) {
    auto content_format_it = options.find(OptionNumber::CONTENT_FORMAT);
    logger_->log(
        SeverityLevel::TRACE,
        "Looking for Content-Format Option to identify payload format.");
    if (content_format_it != options.end()) {
      auto content_format =
          static_pointer_cast<ContentFormat>(content_format_it->second);
      logger_->log(SeverityLevel::TRACE,
                   "Found Content-Format Option. Setting {} bytes as {}",
                   udp_datagram.size(), content_format->getName());
      return make_shared<Payload>(content_format->getIndex(),
                                  move(udp_datagram),
                                  false); // extraced payload datagram MUST be
                                          // set to Network Byte Order
    } else {
      logger_->log(
          SeverityLevel::TRACE,
          "No Content-Format Option found. Setting {} bytes as Octet Stream",
          udp_datagram.size());
      return make_shared<Payload>(
          static_cast<uint16_t>(ContentFormatEncodings::Octet_Stream::index),
          move(udp_datagram),
          false); // extraced payload datagram MUST be set to Network Byte
                  // Order
    }
  } else {
    logger_->log(SeverityLevel::TRACE,
                 "Could not decode CoAP Payload from a given UDP datagram. UDP "
                 "datagram is empty. Assigning empty payload.");
  }
  return PayloadPtr();
}
} // namespace CoAP