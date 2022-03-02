#include "ProxyScheme.hpp"
#include "HSCUL/ByteArray.hpp"

#include <stdexcept>

using namespace std;
using namespace HSCUL;
namespace CoAP {
ProxyScheme::ProxyScheme() : ProxyScheme(string("coap")) {}

ProxyScheme::ProxyScheme(string value)
    : Option(OptionNumber::PROXY_SCHEME, true, false, true, value.size(), 255),
      value_(move(value)) {
  if (value_.size() < 1) {
    throw underflow_error(
        "Proxy Scheme must have a value that is larger than 1 byte");
  }
}

vector<uint8_t> ProxyScheme::encode() {
  return toBytes(value_, ByteOrder::NetworkByteOrder);
}

string ProxyScheme::getValueAsString() { return value_; }

string ProxyScheme::getValue() { return value_; }
} // namespace CoAP