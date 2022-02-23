#include "ProxyUri.hpp"
#include "HSCUL/ByteArray.hpp"

#include <stdexcept>

using namespace std;
using namespace HSCUL;
namespace CoAP {
ProxyUri::ProxyUri() : ProxyUri(string("coap://localhost")) {}

ProxyUri::ProxyUri(string value)
    : Option(OptionNumber::PROXY_URI, true, false, true, value.size(), 1034),
      value_(move(value)) {
  if (value_.size() < 1) {
    throw underflow_error(
        "Proxy URI must have a value that is larger than 1 byte");
  }
}

vector<uint8_t> ProxyUri::encode() {
  return toBytes(value_, ByteOrder::NetworkByteOrder);
}

string ProxyUri::getValueAsString() { return value_; }

string ProxyUri::getValue() { return value_; }
} // namespace CoAP