#include "MaxAge.hpp"
#include "HSCUL/ByteArray.hpp"
#include "HSCUL/Integer.hpp"

#include <stdexcept>

using namespace std;
using namespace HSCUL;
namespace CoAP {
MaxAge::MaxAge() : MaxAge(60) {} // NOLINT(readability-magic-numbers)

MaxAge::MaxAge(size_t value)
    : Option(OptionNumber::MAX_AGE, false, false, true, actualSize(value), 4),
      value_(value) {
  if (value == 0) {
    option_size_ = 0;
  }
}

MaxAge::MaxAge(const vector<uint8_t>& value)
    : MaxAge(toUnsignedInteger(value, ByteOrder::HostByteOrder)) {}

vector<uint8_t> MaxAge::encode() const {
  return toBytes(value_, option_size_, ByteOrder::NetworkByteOrder);
}

string MaxAge::getValueAsString() const { return to_string(value_); }

uint32_t MaxAge::getValue() const { return value_; }
} // namespace CoAP