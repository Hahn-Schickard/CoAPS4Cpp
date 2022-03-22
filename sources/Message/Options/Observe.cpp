#include "Observe.hpp"
#include "HSCUL/ByteArray.hpp"
#include "HSCUL/Integer.hpp"

#include <cmath>
#include <stdexcept>

using namespace std;
using namespace HSCUL;
namespace CoAP {

static constexpr uint32_t MAX_24_BIT_VALUE = 16777215; // 2^24 - 1
static constexpr uint32_t MAX_SERIAL_NUMBER = 8388608; // 2^23
static constexpr uint8_t MAX_LATENCY = 128;            // in seconds

Observe::Observe() : Observe(0) {}

Observe::Observe(size_t value)
    /* Even thought Option size of Observe is 3 Bytes (24 bits), C++ does not
       define a 24-bit integer value as standard, so to avoid having to
       implement a 24-bit integer via bit-fields struct, we choose to use the
       standard uint32_t definition. Furethermore actualSize() function does not
       support custom integer type definitions and it will only return valid
       sizes for uint8_t; uint16_t; uint32_t and uint64_t*/
    : Option(OptionNumber::OBSERVE, false, false, true, actualSize(value), 4),
      value_(value) {
  if (value_ != 0) {
    /* However, to limit the cases where value is larger than 24 bits, we check
     * it inside the ctor and throw overflow_error in case value is too large*/
    if (value_ > MAX_24_BIT_VALUE) {
      throw overflow_error(
          "Observe option value can not be larger than 3 Bytes (24 bits)");
    }
    /* Set correct value size in case it does not fit into uint16_t */
    else if ((value_ > numeric_limits<uint16_t>::max()) &&
             (value_ <= MAX_24_BIT_VALUE)) {
      option_size_ = 3;
    }
  } else {
    /* If value is 0, then it's length is 0 as well */
    option_size_ = 0;
  }
}

Observe::Observe(vector<uint8_t> value)
    : Observe(toUnsignedInteger(value, ByteOrder::HostByteOrder)) {}

vector<uint8_t> Observe::encode() {
  auto result = toBytes(value_, option_size_, ByteOrder::NetworkByteOrder);
  return result;
}

string Observe::getValueAsString() { return to_string(value_); }

uint32_t Observe::getValue() { return value_; }

ObservePtr freshest(ObservePtr cashed, time_t cash_timestamp,
                    ObservePtr incomming, time_t incomming_timestamp) {
  if (incomming_timestamp > cash_timestamp + MAX_LATENCY) {
    /* If the cashed value is older than MAX_LATENCY, the time difference
     * between cashed and inconnming is larger than the largest integer that it
     is meaningful to add to a 24-bit serial number (in other words, it is safe
     to asume that incoming is newer)*/
    return incomming;
  } else {
    auto cashed_value = cashed->getValue();
    auto incomming_value = incomming->getValue();
    /* verify that cashed is less than incomming
      in 24-bit serial number arithmetic  */
    if (((cashed_value < incomming_value) &&
         ((incomming_value - cashed_value) < MAX_SERIAL_NUMBER)) ||
        ((cashed_value > incomming_value) &&
         ((incomming_value - cashed_value) > MAX_SERIAL_NUMBER))) {
      return incomming;
    } else {
      return cashed;
    }
  }
}
} // namespace CoAP