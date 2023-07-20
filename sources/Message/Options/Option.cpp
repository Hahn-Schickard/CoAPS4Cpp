#include "Option.hpp"

#include <stdexcept>

using namespace std;
namespace CoAP {
string toString(OptionNumber option) {
  switch (option) {
  case OptionNumber::RESERVED: {
    return "Reserved";
  }
  case OptionNumber::IF_MATCH: {
    return "If Match";
  }
  case OptionNumber::URI_HOST: {
    return "URI Host";
  }
  case OptionNumber::ETAG: {
    return "ETag";
  }
  case OptionNumber::IF_NONE_MATCH: {
    return "If None Match";
  }
  case OptionNumber::OBSERVE: {
    return "Observe";
  }
  case OptionNumber::URI_PORT: {
    return "URI Port";
  }
  case OptionNumber::LOCATION_PATH: {
    return "Location Path";
  }
  case OptionNumber::OSCORE: {
    return "Oscore";
  }
  case OptionNumber::URI_PATH: {
    return "URI Path";
  }
  case OptionNumber::CONTENT_FORMAT: {
    return "Content Format";
  }
  case OptionNumber::MAX_AGE: {
    return "Max Age";
  }
  case OptionNumber::URI_QUERY: {
    return "URI Query";
  }
  case OptionNumber::ACCEPT: {
    return "Accept";
  }
  case OptionNumber::LOCATION_QUERY: {
    return "Location Query";
  }
  case OptionNumber::BLOCK_2: {
    return "Block 2";
  }
  case OptionNumber::BLOCK_1: {
    return "Block 1";
  }
  case OptionNumber::SIZE_2: {
    return "Size 2";
  }
  case OptionNumber::PROXY_URI: {
    return "Proxy URI";
  }
  case OptionNumber::PROXY_SCHEME: {
    return "Proxy Scheme";
  }
  case OptionNumber::SIZE_1: {
    return "Size 1";
  }
  case OptionNumber::NO_RESPONSE: {
    return "No Response";
  }
  default: {
    return "Malformated";
  }
  }
}

Option::Option(OptionNumber option_number, bool critical, bool repeatable,
               bool unsafe, size_t option_size, size_t max_size)
    : option_number_(option_number), critical_(critical),
      repeatable_(repeatable), unsafe_(unsafe), option_size_(option_size),
      max_size_(max_size) {
  if (max_size_ < option_size_) {
    string error_msg = "Given option exceeds maximum length value of " +
                       to_string(max_size_) + " bytes";
    throw overflow_error(error_msg);
  }
}

bool operator==(const Option &lhs, const Option &rhs) {
  return (lhs.getOptionNumber() == rhs.getOptionNumber() &&
          lhs.encode() == rhs.encode());
}

OptionNumber Option::getOptionNumber() const { return option_number_; }

vector<uint8_t> Option::encode() const{ return vector<uint8_t>(); }

string Option::getValueAsString()const { return string(); }

size_t Option::size()const { return option_size_; }

bool Option::isCritical() const{ return critical_; }

bool Option::isRepeatable()const { return repeatable_; }

bool Option::isUnsafe()const { return unsafe_; }
} // namespace CoAP

namespace std {
// NOLINTBEGIN(readability-magic-numbers)
size_t hash<CoAP::Option>::operator()(const CoAP::Option &value) const {
  size_t opt_number_hash =
      hash<uint16_t>{}((static_cast<uint16_t>(value.getOptionNumber())));
  auto bytes = value.encode();
  size_t value_hash = 0;
  for (size_t i = 0; i < bytes.size(); i++) {
    auto hashed_byte = hash<uint8_t>{}(bytes[i]);
    value_hash |= hashed_byte << (i * 8);
  }
  return (opt_number_hash << bytes.size() * 8) | value_hash;
}
// NOLINTEND(readability-magic-numbers)
} // namespace std