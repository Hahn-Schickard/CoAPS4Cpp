#include "LocationQuery.hpp"
#include "HSCUL/ByteArray.hpp"

using namespace std;
using namespace HSCUL;
namespace CoAP {
LocationQuery::LocationQuery() : LocationQuery(string()) {}

LocationQuery::LocationQuery(string value)
    : Option(OptionNumber::LOCATION_QUERY, value.size(), false, true, false,
             255),
      value_(move(value)) {}

vector<uint8_t> LocationQuery::getValue() {
  return toBytes(value_, ByteOrder::NetworkByteOrder);
}

string LocationQuery::getAsString() { return value_; }
} // namespace CoAP
