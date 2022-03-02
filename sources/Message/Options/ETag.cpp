#include "ETag.hpp"
#include "HSCUL/ByteArray.hpp"
#include "HSCUL/String.hpp"

using namespace std;
using namespace HSCUL;
namespace CoAP {
ETag::ETag(vector<uint8_t> value)
    : Option(OptionNumber::ETAG, false, true, false, value.size(), 8),
      value_(move(value)) {}

vector<uint8_t> ETag::encode() { return value_; }

string ETag::getValueAsString() { return hexify(value_); }

vector<uint8_t> ETag::getValue() { return value_; }
} // namespace CoAP
