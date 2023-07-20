#include "LocationQuery.hpp"
#include "HSCUL/ByteArray.hpp"

using namespace std;
using namespace HSCUL;
namespace CoAP {
LocationQuery::LocationQuery() : LocationQuery(string()) {}

LocationQuery::LocationQuery(const string& value)
    : Option(OptionNumber::LOCATION_QUERY, false, true, false, value.size(),
             255), // NOLINT(readability-magic-numbers)
      value_(value) {}

vector<uint8_t> LocationQuery::encode() const { return toBytes(value_); }

string LocationQuery::getValueAsString() const { return value_; }

string LocationQuery::getValue() const { return value_; }
} // namespace CoAP
