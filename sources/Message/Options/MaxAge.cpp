#include "MaxAge.hpp"
#include "HSCUL/ByteArray.hpp"
#include "HSCUL/Integer.hpp"

#include <stdexcept>

using namespace std;
using namespace HSCUL;
namespace CoAP {
MaxAge::MaxAge() : MaxAge(60) {}

MaxAge::MaxAge(uint32_t value)
    : Option(OptionNumber::MAX_AGE, false, false, true,
             actualSize((size_t)value), 4),
      value_(value) {}

MaxAge::MaxAge(vector<uint8_t> value)
    : Option(OptionNumber::MAX_AGE, value.size(), false, false, true, 4),
      value_(toUnsignedInteger(value, ByteOrder::HostByteOrder)) {}

vector<uint8_t> MaxAge::encode() {
  return toBytes(value_, ByteOrder::NetworkByteOrder);
}

string MaxAge::getValueAsString() { return to_string(value_); }

uint64_t MaxAge::getValue() { return value_; }
} // namespace CoAP