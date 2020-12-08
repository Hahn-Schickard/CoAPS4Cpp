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
  default: { return "Malformated"; }
  }
}

Option::Option() : Option(OptionNumber::RESERVED, 0, false, false, false, 0) {}

Option::Option(OptionNumber option_number, size_t option_size, bool critical,
               bool repeatable, bool unsafe, size_t max_size)
    : option_number_(option_number), option_size_(option_size),
      critical_(critical), repeatable_(repeatable), unsafe_(unsafe),
      max_size_(max_size) {
  if (max_size_ < option_size_) {
    string error_msg = "Given option exceeds maximum lenght value of " +
                       to_string(max_size_) + " bytes";
    throw out_of_range(error_msg);
  }
}

bool operator==(Option &lhs, Option &rhs) {
  return (lhs.getOptionNumber() == rhs.getOptionNumber() &&
          lhs.getValue() == rhs.getValue());
}

OptionNumber Option::getOptionNumber() { return option_number_; }

vector<uint8_t> Option::getValue() { return vector<uint8_t>(); }

string Option::getAsString() { return string(); }

size_t Option::size() { return option_size_; }

bool Option::isCritical() { return critical_; }

bool Option::isRepeatable() { return repeatable_; }

bool Option::isUnsafe() { return unsafe_; }
} // namespace CoAP

namespace std {
size_t hash<CoAP::Option>::operator()(CoAP::Option &value) const {
  size_t opt_number_hash =
      hash<uint16_t>{}((static_cast<uint16_t>(value.getOptionNumber())));
  auto bytes = value.getValue();
  size_t value_hash = 0;
  for (size_t i = 0; i < bytes.size(); i++) {
    auto hashed_byte = hash<uint8_t>{}(bytes[i]);
    value_hash |= hashed_byte << (i * 8);
  }
  return (opt_number_hash << bytes.size() * 8) | value_hash;
}
} // namespace std