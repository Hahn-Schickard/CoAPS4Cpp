#include "LocationPath.hpp"
#include "HSCUL/ByteArray.hpp"

#include <stdexcept>

using namespace std;
using namespace HSCUL;
namespace CoAP {
LocationPath::LocationPath() : LocationPath(string()) {}

LocationPath::LocationPath(const string& value)
    : Option(OptionNumber::LOCATION_PATH, false, true, false, value.size(),
             255), // NOLINT(readability-magic-numbers)
      value_(value) {
  if (value_ == ".") {
    throw invalid_argument("Location Path can not be equal to .");
  } else if (value_ == "..") {
    throw invalid_argument("Location Path can not be equal to ..");
  }
}

vector<uint8_t> LocationPath::encode() const { return toBytes(value_); }

string LocationPath::getValueAsString() const { return value_; }

string LocationPath::getValue() const { return value_; }
} // namespace CoAP