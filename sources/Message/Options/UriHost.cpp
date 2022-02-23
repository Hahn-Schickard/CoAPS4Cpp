#include "UriHost.hpp"
#include "HSCUL/ByteArray.hpp"

#include <stdexcept>

using namespace std;
using namespace HSCUL;
namespace CoAP {
UriHost::UriHost() : UriHost(string("localhost")) {}

UriHost::UriHost(string value)
    : Option(OptionNumber::URI_HOST, true, false, true, value.size(), 255),
      value_(move(value)) {
  if (value_.size() < 1) {
    throw underflow_error(
        "Proxy URI must have a value that is larger than 1 byte");
  }
}

vector<uint8_t> UriHost::encode() {
  return toBytes(value_, ByteOrder::NetworkByteOrder);
}

string UriHost::getValueAsString() { return value_; }

string UriHost::getValue() { return value_; }
} // namespace CoAP