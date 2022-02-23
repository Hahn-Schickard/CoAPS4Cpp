#include "UriPort.hpp"
#include "HSCUL/ByteArray.hpp"
#include "HSCUL/Integer.hpp"

using namespace std;
using namespace HSCUL;
namespace CoAP {
UriPort::UriPort() : UriPort(5683) {}

UriPort::UriPort(uint16_t value)
    : Option(OptionNumber::URI_PORT, true, false, true,
             actualSize((size_t)value), 2),
      value_(value) {}

UriPort::UriPort(std::vector<uint8_t> value)
    : Option(OptionNumber::URI_PORT, true, false, true, value.size(), 2),
      value_(toUnsignedInteger(value, ByteOrder::HostByteOrder)) {}

vector<uint8_t> UriPort::encode() {
  return toBytes(value_, ByteOrder::NetworkByteOrder);
}

string UriPort::getValueAsString() { return to_string(value_); }

uint16_t UriPort::getValue() { return value_; }
} // namespace CoAP