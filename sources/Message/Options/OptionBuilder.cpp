
#include "OptionBuilder.hpp"
#include "Accept.hpp"
#include "ContentFormat.hpp"
#include "ETag.hpp"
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
#include "HSCUL/Integer.hpp"
#include "HSCUL/String.hpp"

#include <algorithm>
#include <netinet/in.h>
#include <stdexcept>

using namespace std;
using namespace HSCUL;

namespace CoAP {
static constexpr auto BYTE_MSB_MASK = 0xF0;
static constexpr auto BYTE_LSB_MASK = 0xF;
static constexpr auto BYTE_LONG = 0xD;
static constexpr auto BYTE_LONG_OFFSET = 0xD;
static constexpr auto SHORT_LONG = 0xE;
static constexpr auto SHORT_LONG_OFFSET = 0x10D;
static constexpr auto PAYLOAD_DELTA = 0xF;
static constexpr auto PAYLOAD_MARKER = 0xFF;

OptionPtr build(OptionNumber option, const string& value) {
  OptionPtr result;
  switch (option) {
  case OptionNumber::URI_HOST: {
    return make_shared<UriHost>(value);
  }
  case OptionNumber::IF_NONE_MATCH: {
    return make_shared<IfNoneMatch>();
  }
  case OptionNumber::OBSERVE: {
    return make_shared<Observe>((uint32_t)stoi(value));
  }
  case OptionNumber::URI_PATH: {
    return make_shared<UriPath>(value);
  }
  case OptionNumber::CONTENT_FORMAT: {
    return make_shared<ContentFormat>((uint16_t)stoi(value));
  }
  case OptionNumber::MAX_AGE: {
    return make_shared<MaxAge>((uint64_t)stoi(value));
  }
  case OptionNumber::URI_QUERY: {
    return make_shared<UriQuery>(value);
  }
  case OptionNumber::ACCEPT: {
    return make_shared<Accept>((uint16_t)stoi(value));
  }
  case OptionNumber::LOCATION_QUERY: {
    return make_shared<LocationQuery>(value);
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
    return make_shared<ProxyUri>(value);
  }
  case OptionNumber::PROXY_SCHEME: {
    return make_shared<ProxyScheme>(value);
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
    return make_shared<LocationPath>(value);
  }
  case OptionNumber::RESERVED:
  default: {
    string error_msg = toString(option) + " is not handled";
    throw domain_error(error_msg);
  }
  }
}

OptionPtr build(OptionNumber option, const vector<uint8_t>& value) {
  switch (option) {
  case OptionNumber::IF_MATCH: {
    return make_shared<IfMatch>(value);
  }
  case OptionNumber::ETAG: {
    return make_shared<ETag>(value);
  }
  default: {
    string error_msg =
        toString(option) + " does not accept vector<uint8_t> as a value!";
    throw invalid_argument(error_msg);
  }
  }
}

OptionPtr build(OptionNumber option, size_t value) {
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
  case OptionNumber::SIZE_1: {
    return make_shared<Size1>(value);
  }
  case OptionNumber::MAX_AGE: {
    return make_shared<MaxAge>(value);
  }
  case OptionNumber::OBSERVE: {
    return make_shared<Observe>(value);
  }
  default: {
    string error_msg =
        toString(option) + " does not accept integer as a value!";
    throw invalid_argument(error_msg);
  }
  }
}

OptionPtr build(OptionNumber option, const OptionPtr& value) {
  if (value) {
    switch (option) {
    case OptionNumber::ACCEPT: {
      if (value->getOptionNumber() == OptionNumber::CONTENT_FORMAT) {
        auto content_format = dynamic_pointer_cast<ContentFormat>(value);
        return make_shared<Accept>(content_format->getIndex());
      } else {
        throw invalid_argument(
            "Accept Option can only be built with ContentFormat "
            "Option as it's value");
      }
    }
    default: {
      string error_msg =
          toString(option) + " does not accept OptionPtr as a value!";
      throw invalid_argument(error_msg);
    }
    }
  } else {
    throw runtime_error("OptionPtr value can not be empty when building an "
                        "option with OptionPtr value!");
  }
}

// NOLINTBEGIN(readability-magic-numbers)
vector<uint8_t> makeOptionHeader(uint16_t delta, uint16_t length = 0) {
  // option header is always atleast 1 byte long
  // first byte is always split into 2 parts, each 4 bits long
  uint8_t first_byte = 0;
  // option header may have extionsions to delta and length fields
  // extenstions start with delta extensions, if there are any then are followed
  // by length extensions
  vector<uint8_t> extensions;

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
    extensions.push_back(delta_extension);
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
    extensions.insert(extensions.end(), bytes.begin(), bytes.end());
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
    extensions.push_back(length_extension);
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
    extensions.insert(extensions.end(), bytes.begin(), bytes.end());
  }
// NOLINTEND(readability-magic-numbers)

  vector<uint8_t> result;
  result.push_back(first_byte);
  if (!extensions.empty()){
    result.insert(result.end(), extensions.begin(), extensions.end());}

  return result;
}

vector<uint8_t> encode(const Options& options) {
  vector<uint8_t> result;
  if (!options.empty()) {
    auto previous_option = make_shared<Option>();
    for (const auto& option_it : options) {
      auto option = option_it.second;
      auto offset = static_cast<uint16_t>(option->getOptionNumber()) -
                    static_cast<uint16_t>(previous_option->getOptionNumber());
      vector<uint8_t> header = makeOptionHeader(offset, option->size());
      result.insert(result.end(), header.begin(), header.end());
      vector<uint8_t> value = option->encode();
      result.insert(result.end(), value.begin(), value.end());
      previous_option = option;
    }
  }
  return result;
}

Options &operator+=(Options &buffer, const OptionPtr &option) {
  buffer.emplace(option->getOptionNumber(), option);
  return buffer;
}
} // namespace CoAP
