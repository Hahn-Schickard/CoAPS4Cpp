#include "Size1.hpp"
#include "HSCUL/ByteArray.hpp"

using namespace std;
using namespace HSCUL;
namespace CoAP {
Size1::Size1() : Size1(0) {}

Size1::Size1(size_t value)
    : Option(OptionNumber::SIZE_1, actualSize(value), false, false, false, 4),
      value_(value) {}

Size1::Size1(vector<uint8_t> value)
    : Option(OptionNumber::SIZE_1, value.size(), false, false, false, 4) {
  if (!value.empty()) {
    uint64_t concat_value = 0;
    uint8_t offset = 0;
    for (auto byte : value) {
      concat_value = concat_value | byte << offset;
      offset += 8;
    }
    value_ = concat_value;
  }
}

vector<uint8_t> Size1::getValue() {
  return toBytes(value_, ByteOrder::NetworkByteOrder);
}

string Size1::getAsString() { return to_string(value_); }

uint64_t Size1::getAsLong() { return value_; }
} // namespace CoAP