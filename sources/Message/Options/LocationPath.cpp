#include "LocationPath.hpp"
#include "HSCUL/ByteArray.hpp"

#include <stdexcept>

using namespace std;
using namespace HSCUL;
namespace CoAP {
LocationPath::LocationPath() : LocationPath(string()) {}

LocationPath::LocationPath(string value)
    : Option(OptionNumber::LOCATION_PATH, false, true, false, value.size(),
             255),
      value_(move(value)) {
  if (value_ == ".") {
    throw invalid_argument("Location Path can not be equal to .");
  } else if (value_ == "..") {
    throw invalid_argument("Location Path can not be equal to ..");
  }
}

vector<uint8_t> LocationPath::encode() {
  return toBytes(value_, ByteOrder::NetworkByteOrder);
}

string LocationPath::getValueAsString() { return value_; }

string LocationPath::getValue() { return value_; }
} // namespace CoAP