#include "UriQuery.hpp"
#include "HSCUL/ByteArray.hpp"

using namespace std;
using namespace HSCUL;
namespace CoAP {
UriQuery::UriQuery() : UriQuery(string()) {}

UriQuery::UriQuery(string value)
    : Option(OptionNumber::URI_QUERY, value.size(), true, true, true, 255),
      value_(move(value)) {}

vector<uint8_t> UriQuery::getValue() {
  return toBytes(value_, ByteOrder::NetworkByteOrder);
}

string UriQuery::getAsString() { return value_; }
} // namespace CoAP