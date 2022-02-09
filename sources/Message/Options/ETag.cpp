#include "ETag.hpp"
#include "HSCUL/ByteArray.hpp"

using namespace std;
using namespace HSCUL;
namespace CoAP {
ETag::ETag() : ETag(string()) {}

ETag::ETag(string value)
    : Option(OptionNumber::ETAG, value.size(), false, true, false, 8),
      value_(move(value)) {}

vector<uint8_t> ETag::getValue() {
  return toBytes(value_, ByteOrder::NetworkByteOrder);
}

string ETag::getAsString() { return value_; }
} // namespace CoAP
