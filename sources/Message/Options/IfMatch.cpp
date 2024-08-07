#include "IfMatch.hpp"
#include "HSCUL/ByteArray.hpp"
#include "HSCUL/String.hpp"

using namespace std;
using namespace HSCUL;
namespace CoAP {
IfMatch::IfMatch() : IfMatch(vector<uint8_t>()) {}

IfMatch::IfMatch(const vector<uint8_t>& value)
    // NOLINTNEXTLINE(readability-magic-numbers)
    : Option(OptionNumber::IF_MATCH, true, true, false, value.size(), 8),
      value_(value) {}

vector<uint8_t> IfMatch::encode() const { return value_; }

string IfMatch::getValueAsString() const { return hexify(value_); }

vector<uint8_t> IfMatch::getValue() const { return value_; }
} // namespace CoAP