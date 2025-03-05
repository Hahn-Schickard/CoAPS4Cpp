#include "UriHost.hpp"
#include "HSCUL/ByteArray.hpp"

#include <stdexcept>

using namespace std;
using namespace HSCUL;
namespace CoAP {
UriHost::UriHost() : UriHost(string("localhost")) {}

UriHost::UriHost(const string& value)
    // NOLINTNEXTLINE(readability-magic-numbers)
    : Option(OptionNumber::URI_Host, true, false, true, value.size(), 255),
      value_(value) {
  if (value_.empty()) {
    throw underflow_error(
        "Proxy URI must have a value that is larger than 1 byte");
  }
}

vector<uint8_t> UriHost::encode() const { return toBytes(value_); }

string UriHost::getValueAsString() const { return value_; }

string UriHost::getValue() const { return value_; }
} // namespace CoAP