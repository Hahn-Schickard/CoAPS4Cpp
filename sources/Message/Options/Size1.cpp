#include "Size1.hpp"
#include "HSCUL/ByteArray.hpp"
#include "HSCUL/Integer.hpp"

using namespace std;
using namespace HSCUL;
namespace CoAP {
Size1::Size1() : Size1(0) {}

Size1::Size1(size_t value)
    : Option(OptionNumber::SIZE_1, false, false, false, actualSize(value), 4),
      value_(value) {
  if (value == 0) {
    option_size_ = 0;
  }
}

Size1::Size1(vector<uint8_t> value)
    : Option(OptionNumber::SIZE_1, false, false, false, value.size(), 4),
      value_(toUnsignedInteger(value, ByteOrder::HostByteOrder)) {}

vector<uint8_t> Size1::encode() {
  if (value_ != 0) {
    return toBytes(value_, ByteOrder::NetworkByteOrder);
  } else {
    return vector<uint8_t>();
  }
}

string Size1::getValueAsString() { return to_string(value_); }

uint32_t Size1::getValue() { return value_; }
} // namespace CoAP