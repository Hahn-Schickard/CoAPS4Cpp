#include "UriPort.hpp"
#include "HSCUL/ByteArray.hpp"
#include "HSCUL/Integer.hpp"

using namespace std;
using namespace HSCUL;
namespace CoAP {
UriPort::UriPort() : UriPort(5683) {}

UriPort::UriPort(size_t value)
    : Option(OptionNumber::URI_PORT, true, false, true, actualSize(value), 2),
      value_(value) {
  if (value == 0) {
    option_size_ = 0;
  }
}

UriPort::UriPort(vector<uint8_t> value)
    : UriPort(toUnsignedInteger(value, ByteOrder::HostByteOrder)) {}

vector<uint8_t> UriPort::encode() {
  return toBytes(value_, option_size_, ByteOrder::NetworkByteOrder);
}

string UriPort::getValueAsString() { return to_string(value_); }

uint16_t UriPort::getValue() { return value_; }
} // namespace CoAP