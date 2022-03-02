#include "UriQuery.hpp"
#include "HSCUL/ByteArray.hpp"

using namespace std;
using namespace HSCUL;
namespace CoAP {
UriQuery::UriQuery() : UriQuery(string()) {}

UriQuery::UriQuery(string value)
    : Option(OptionNumber::URI_QUERY, true, true, true, value.size(), 255),
      value_(move(value)) {}

vector<uint8_t> UriQuery::encode() {
  return toBytes(value_, ByteOrder::NetworkByteOrder);
}

string UriQuery::getValueAsString() { return value_; }

string UriQuery::getValue() { return value_; }
} // namespace CoAP