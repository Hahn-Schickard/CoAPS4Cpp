#include "ETag.hpp"
#include "HSCUL/ByteArray.hpp"
#include "HSCUL/String.hpp"

using namespace std;
using namespace HSCUL;
namespace CoAP {
ETag::ETag(const vector<uint8_t>& value)
    // NOLINTNEXTLINE(readability-magic-numbers)
    : Option(OptionNumber::ETAG, false, true, false, value.size(), 8),
      value_(value) {}

vector<uint8_t> ETag::encode() const { return value_; }

string ETag::getValueAsString() const { return hexify(value_); }

vector<uint8_t> ETag::getValue() const { return value_; }
} // namespace CoAP
