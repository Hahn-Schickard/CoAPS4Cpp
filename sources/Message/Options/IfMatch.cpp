#include "IfMatch.hpp"
#include "HSCUL/ByteArray.hpp"
#include "HSCUL/String.hpp"

using namespace std;
using namespace HSCUL;
namespace CoAP {
IfMatch::IfMatch() : IfMatch(vector<uint8_t>()) {}

IfMatch::IfMatch(vector<uint8_t> value)
    : Option(OptionNumber::IF_MATCH, true, true, false, value.size(), 8),
      value_(move(value)) {}

vector<uint8_t> IfMatch::encode() { return value_; }

string IfMatch::getValueAsString() { return hexify(value_); }

vector<uint8_t> IfMatch::getValue() { return value_; }
} // namespace CoAP