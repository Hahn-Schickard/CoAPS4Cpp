#include "UriQuery.hpp"
#include "HSCUL/ByteArray.hpp"

using namespace std;
using namespace HSCUL;
namespace CoAP {
UriQuery::UriQuery() : UriQuery(string()) {}

UriQuery::UriQuery(const string& value)
    // NOLINTNEXTLINE(readability-magic-numbers)
    : Option(OptionNumber::URI_QUERY, true, true, true, value.size(), 255),
      value_(value) {}

vector<uint8_t> UriQuery::encode() const { return toBytes(value_); }

string UriQuery::getValueAsString() const { return value_; }

string UriQuery::getValue() const { return value_; }
} // namespace CoAP