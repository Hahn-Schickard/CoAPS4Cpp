#include "ProxyUri.hpp"
#include "HSCUL/ByteArray.hpp"

#include <stdexcept>

using namespace std;
using namespace HSCUL;
namespace CoAP {
ProxyUri::ProxyUri() : ProxyUri(string("coap://localhost")) {}

ProxyUri::ProxyUri(const string& value)
    // NOLINTNEXTLINE(readability-magic-numbers)
    : Option(OptionNumber::Proxy_URI, true, false, true, value.size(), 1034),
      value_(value) {
  if (value_.empty()) {
    throw underflow_error(
        "Proxy URI must have a value that is larger than 1 byte");
  }
}

vector<uint8_t> ProxyUri::encode() const { return toBytes(value_); }

string ProxyUri::getValueAsString() const { return value_; }

string ProxyUri::getValue() const { return value_; }
} // namespace CoAP