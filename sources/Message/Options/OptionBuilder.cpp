
#include "OptionBuilder.hpp"
#include "Accept.hpp"
#include "ContentFormat.hpp"
#include "ETag.hpp"
#include "IfMatch.hpp"
#include "IfNoneMatch.hpp"
#include "LocationPath.hpp"
#include "LocationQuery.hpp"
#include "MaxAge.hpp"
#include "ProxyScheme.hpp"
#include "ProxyUri.hpp"
#include "Size1.hpp"
#include "UriHost.hpp"
#include "UriPath.hpp"
#include "UriPort.hpp"
#include "UriQuery.hpp"

#include "HSCUL/ByteArray.hpp"
#include "HSCUL/Integer.hpp"
#include "HSCUL/String.hpp"

#include <algorithm>
#include <netinet/in.h>
#include <stdexcept>

#define BYTE_MSB_MASK 0xF0
#define BYTE_LSB_MASK 0xF
#define BYTE_LONG 0xD
#define BYTE_LONG_OFFSET 0xD
#define SHORT_LONG 0xE
#define SHORT_LONG_OFFSET 0x10D
#define PAYLOAD_DELTA 0xF
#define PAYLOAD_MARKER 0xFF

using namespace std;
using namespace HSCUL;

namespace CoAP {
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

OptionPtr build(OptionNumber option, string value) {
  OptionPtr result;
  switch (option) {
  case OptionNumber::IF_MATCH: {
    return make_shared<IfMatch>(move(value));
  }
  case OptionNumber::URI_HOST: {
    return make_shared<UriHost>(move(value));
  }
  case OptionNumber::ETAG: {
    return make_shared<ETag>(move(value));
  }
  case OptionNumber::IF_NONE_MATCH: {
    return make_shared<IfNoneMatch>();
  }
  case OptionNumber::OBSERVE: {
    throw OptionIsNotImplemented("Observe");
  }
  case OptionNumber::URI_PATH: {
    return make_shared<UriPath>(move(value));
  }
  case OptionNumber::CONTENT_FORMAT: {
    return make_shared<ContentFormat>((uint16_t)stoi(move(value)));
  }
  case OptionNumber::MAX_AGE: {
    return make_shared<MaxAge>((uint64_t)stoi(value));
  }
  case OptionNumber::URI_QUERY: {
    return make_shared<UriQuery>(move(value));
  }
  case OptionNumber::ACCEPT: {
    return make_shared<Accept>((uint16_t)stoi(move(value)));
  }
  case OptionNumber::LOCATION_QUERY: {
    return make_shared<LocationQuery>(move(value));
  }
  case OptionNumber::BLOCK_2: {
    throw OptionIsNotImplemented("Block 2");
  }
  case OptionNumber::BLOCK_1: {
    throw OptionIsNotImplemented("Block 1");
  }
  case OptionNumber::SIZE_2: {
    throw OptionIsNotImplemented("Size 2");
  }
  case OptionNumber::PROXY_URI: {
    return make_shared<ProxyUri>(move(value));
  }
  case OptionNumber::PROXY_SCHEME: {
    return make_shared<ProxyScheme>(move(value));
  }
  case OptionNumber::SIZE_1: {
    return make_shared<Size1>((uint64_t)stoi(value));
  }
  case OptionNumber::NO_RESPONSE: {
    throw OptionIsNotImplemented("No Response");
  }
  case OptionNumber::OSCORE: {
    throw OptionIsNotImplemented("Oscore");
  }
  case OptionNumber::URI_PORT: {
    return make_shared<UriPort>((uint16_t)stoi(value));
  }
  case OptionNumber::LOCATION_PATH: {
    return make_shared<LocationPath>(move(value));
  }
  case OptionNumber::RESERVED:
  default: {
    string error_msg = toString(option) + " is not handled";
    throw domain_error(error_msg);
  }
  }
}

OptionPtr build(OptionNumber option, uint16_t value) {
  switch (option) {
  case OptionNumber::CONTENT_FORMAT: {
    return make_shared<ContentFormat>(value);
  }
  case OptionNumber::ACCEPT: {
    return make_shared<Accept>(value);
  }
  case OptionNumber::URI_PORT: {
    return make_shared<UriPort>(value);
  }
  default: {
    string error_msg =
        toString(option) + " does not accept uint16_t as a value!";
    throw domain_error(error_msg);
  }
  }
}

OptionPtr build(OptionNumber option, uint64_t value) {
  switch (option) {
  case OptionNumber::SIZE_1: {
    return make_shared<Size1>(value);
  }
  default: {
    string error_msg =
        toString(option) + " does not accept uint64_t as a value!";
    throw domain_error(error_msg);
  }
  }
}

OptionPtr build(OptionNumber option, OptionPtr value) {
  if (value) {
    switch (option) {
    case OptionNumber::ACCEPT: {
      if (value->getOptionNumber() == OptionNumber::CONTENT_FORMAT) {
        auto content_format = dynamic_pointer_cast<ContentFormat>(value);
        return make_shared<Accept>(content_format->getIndex());
      } else {
        throw domain_error("Accept Option can only be built with ContentFormat "
                           "Option as it's value");
      }
    }
    default: {
      string error_msg =
          toString(option) + " does not accept OptionPtr as a value!";
      throw domain_error(error_msg);
    }
    }
  } else {
    throw runtime_error("OptionPtr value can not be empty when building an "
                        "option with OptionPtr value!");
  }
}

vector<uint8_t> makeOptionHeader(uint16_t delta, uint16_t length = 0) {
  // option header is always atleast 1 byte long
  // first byte is always split into 2 parts, each 4 bits long
  uint8_t first_byte = 0;
  // option header may have extionsions to delta and length fields
  // extenstions start with delta extensions, if there are any then are followed
  // by length extensions
  vector<uint8_t> extentions;

  // check if delta fits into first half
  // even thought max_value of 4 bits number is (2^4) - 1 = 15
  // values 13, 14 and 15 are reserved
  if (delta < 13) {
    // set option delta
    // shift option delta by 4 bits for option length
    first_byte += delta << 4;
  } else if (delta < 255) {
    // indicate that option delta is 8 bits long
    // shift option delta by 4 bits for option length
    first_byte += 13 << 4;
    // this WILL always be less than std::numeric_limits<uint8_t>::max
    uint8_t delta_extension = delta - 13;
    // add a byte of delta extension
    extentions.push_back(delta_extension);
  } else {
    // indicate that option delta is 16 bits long
    // shift option delta by 4 bits for option length
    first_byte += 14 << 4;
    // this WILL always be more than std::numeric_limits<uint8_t>::max but less
    // than std::numeric_limits<uint16_t>::max
    uint16_t delta_extension = delta - 269;
    // convert delta extension into an NBO byte array
    auto bytes = HSCUL::toBytes(delta_extension, ByteOrder::NetworkByteOrder);
    // append the bytes
    extentions.insert(extentions.end(), bytes.begin(), bytes.end());
  }

  // check if option length fits into second half
  // same limitations as for option delta, values 13, 14 and 15 are reserved
  if (length < 13) {
    // add the remaining 4 bits
    first_byte += length;
  } else if (length < 255) {
    // indicate that option length is 8 bits long
    first_byte += 13;
    // this WILL always be less than std::numeric_limits<uint8_t>::max
    uint8_t length_extension = length - 13;
    // add a byte of length extension
    extentions.push_back(length_extension);
  } else {
    // indicate that option length is 16 bits long
    // shift option delta by 4 bits for option length
    first_byte += 14 << 4;
    // this WILL always be more than std::numeric_limits<uint8_t>::max but less
    // than std::numeric_limits<uint16_t>::max
    uint16_t length_extension = delta - 269;
    // convert delta extension into an NBO byte array
    auto bytes = HSCUL::toBytes(length_extension, ByteOrder::NetworkByteOrder);
    // append the bytes
    extentions.insert(extentions.end(), bytes.begin(), bytes.end());
  }

  vector<uint8_t> result;
  result.push_back(first_byte);
  if (!extentions.empty())
    result.insert(result.end(), extentions.begin(), extentions.end());

  return result;
}

vector<uint8_t> encode(Options options) {
  vector<uint8_t> result;
  if (!options.empty()) {
    auto previous_option = make_shared<Option>();
    for (auto option_it : options) {
      auto option = option_it.second;
      auto offset = static_cast<uint16_t>(option->getOptionNumber()) -
                    static_cast<uint16_t>(previous_option->getOptionNumber());
      vector<uint8_t> header = makeOptionHeader(offset, option->size());
      result.insert(result.end(), header.begin(), header.end());
      vector<uint8_t> value = option->getValue();
      result.insert(result.end(), value.begin(), value.end());
      previous_option = option;
    }
  }
  return result;
}

OptionPtr build(OptionPtr previous, deque<uint8_t> &option) {
  unsigned short delta;
  unsigned short length;
  size_t option_size;
  OptionNumber option_number;

  if (!option.empty()) {
    if (option[0] != PAYLOAD_MARKER) {
      option_size = 1;

      uint8_t msb = option[0] >> 4;
      switch (msb) {
      case BYTE_LONG: {
        delta = option[1] + BYTE_LONG_OFFSET;
        option_size++;
        break;
      }
      case SHORT_LONG: {
        delta = option[1] + option[2] + SHORT_LONG_OFFSET;
        option_size += 2;
        break;
      }
      case PAYLOAD_DELTA: {
        string error_msg =
            "Malformated CoAP option: Delta set to 0xF, but the byte " +
            HSCUL::hexify(vector<uint8_t>{option[0], option[1]}) +
            " is not equal to 0xFF";
        throw domain_error(move(error_msg));
      }
      default: {
        delta = msb;
        break;
      }
      }

      uint8_t lsb = option[0] & BYTE_LSB_MASK;
      switch (lsb) {
      case BYTE_LONG: {
        length = option[1] + BYTE_LONG_OFFSET;
        option_size++;
        break;
      }
      case SHORT_LONG: {
        length = option[1] + option[2] + SHORT_LONG_OFFSET;
        option_size += 2;
        break;
      }
      case PAYLOAD_DELTA: {
        string error_msg =
            "Malformated CoAP option: Length is set to 0xF, but the byte " +
            HSCUL::hexify(vector<uint8_t>{option[0], option[1]}) +
            " is not equal to 0xFF";
        throw domain_error(move(error_msg));
      }
      default: {
        length = lsb;
        break;
      }
      }

      if (previous) {
        option_number = makeOptionNumber(
            delta + static_cast<int>(previous->getOptionNumber()));
      } else {
        option_number = makeOptionNumber(delta);
      }

      OptionPtr result;
      switch (option_number) {
      case OptionNumber::IF_MATCH: {
        string option_value = string(option.begin() + option_size,
                                     option.begin() + option_size + length);
        result = make_shared<IfMatch>(option_value);
        break;
      }
      case OptionNumber::URI_HOST: {
        string option_value = string(option.begin() + option_size,
                                     option.begin() + option_size + length);
        result = make_shared<UriHost>(option_value);
        break;
      }
      case OptionNumber::ETAG: {
        string option_value = string(option.begin() + option_size,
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
        result = make_shared<UriPort>(option_value);
        break;
      }
      case OptionNumber::LOCATION_PATH: {
        string option_value = string(option.begin() + option_size,
                                     option.begin() + option_size + length);
        result = make_shared<LocationPath>(option_value);
        break;
      }
      case OptionNumber::URI_PATH: {
        string option_value = string(option.begin() + option_size,
                                     option.begin() + option_size + length);
        result = make_shared<UriPath>(option_value);
        break;
      }
      case OptionNumber::CONTENT_FORMAT: {
        vector<uint8_t> option_value(option.begin() + option_size,
                                     option.begin() + option_size + length);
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
        string option_value = string(option.begin() + option_size,
                                     option.begin() + option_size + length);
        result = make_shared<UriQuery>(option_value);
        break;
      }
      case OptionNumber::ACCEPT: {
        vector<uint8_t> option_value(option.begin() + option_size,
                                     option.begin() + option_size + length);
        result = make_shared<Accept>(option_value);
        break;
      }
      case OptionNumber::LOCATION_QUERY: {
        string option_value = string(option.begin() + option_size,
                                     option.begin() + option_size + length);
        result = make_shared<LocationQuery>(option_value);
        break;
      }
      case OptionNumber::PROXY_URI: {
        string option_value = string(option.begin() + option_size,
                                     option.begin() + option_size + length);
        result = make_shared<ProxyUri>(option_value);
        break;
      }
      case OptionNumber::PROXY_SCHEME: {
        string option_value = string(option.begin() + option_size,
                                     option.begin() + option_size + length);
        result = make_shared<ProxyScheme>(option_value);
        break;
      }
      case OptionNumber::SIZE_1: {
        vector<uint8_t> option_value(option.begin() + option_size,
                                     option.begin() + option_size + length);
        result = make_shared<Size1>(option_value);
        break;
      }
      case OptionNumber::RESERVED:
      default: { throw runtime_error("Option number was not set"); }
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

Options &operator+=(Options &buffer, const OptionPtr &option) {
  buffer.emplace(option->getOptionNumber(), option);
  return buffer;
}
} // namespace CoAP
