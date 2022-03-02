#include "LocationQuery.hpp"
#include "HSCUL/ByteArray.hpp"

using namespace std;
using namespace HSCUL;
namespace CoAP {
LocationQuery::LocationQuery() : LocationQuery(string()) {}

LocationQuery::LocationQuery(string value)
    : Option(OptionNumber::LOCATION_QUERY, false, true, false, value.size(),
             255),
      value_(move(value)) {}

vector<uint8_t> LocationQuery::encode() {
  return toBytes(value_, ByteOrder::NetworkByteOrder);
}

string LocationQuery::getValueAsString() { return value_; }

string LocationQuery::getValue() { return value_; }
} // namespace CoAP
