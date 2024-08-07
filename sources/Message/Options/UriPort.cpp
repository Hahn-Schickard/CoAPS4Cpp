#include "UriPort.hpp"
#include "HSCUL/ByteArray.hpp"
#include "HSCUL/Integer.hpp"

using namespace std;
using namespace HSCUL;
namespace CoAP {
UriPort::UriPort() : UriPort(5683) {} // NOLINT(readability-magic-numbers)

UriPort::UriPort(size_t value)
    // NOLINTNEXTLINE(readability-magic-numbers)
    : Option(OptionNumber::URI_PORT, true, false, true, actualSize(value), 2),
      value_(value) {
  if (value == 0) {
    option_size_ = 0;
  }
}

UriPort::UriPort(const vector<uint8_t>& value)
    : UriPort(toUnsignedInteger(value, ByteOrder::HostByteOrder)) {}

vector<uint8_t> UriPort::encode() const {
  return toBytes(value_, option_size_, ByteOrder::NetworkByteOrder);
}

string UriPort::getValueAsString() const { return to_string(value_); }

uint16_t UriPort::getValue() const { return value_; }
} // namespace CoAP