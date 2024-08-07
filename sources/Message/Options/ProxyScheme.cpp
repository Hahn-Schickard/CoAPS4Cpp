#include "ProxyScheme.hpp"
#include "HSCUL/ByteArray.hpp"

#include <stdexcept>

using namespace std;
using namespace HSCUL;
namespace CoAP {
ProxyScheme::ProxyScheme() : ProxyScheme(string("coap")) {}

ProxyScheme::ProxyScheme(const string& value)
    // NOLINTNEXTLINE(readability-magic-numbers)
    : Option(OptionNumber::PROXY_SCHEME, true, false, true, value.size(), 255),
      value_(value) {
  if (value_.empty()) {
    throw underflow_error(
        "Proxy Scheme must have a value that is larger than 1 byte");
  }
}

vector<uint8_t> ProxyScheme::encode() const { return toBytes(value_); }

string ProxyScheme::getValueAsString() const { return value_; }

string ProxyScheme::getValue() const { return value_; }
} // namespace CoAP