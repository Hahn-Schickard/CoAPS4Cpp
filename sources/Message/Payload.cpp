#include "Payload.hpp"

#include "HSCUL/ByteArray.hpp"

using namespace std;
using namespace HSCUL;

namespace CoAP {
Payload::Payload(
    uint16_t format_type_index, const vector<uint8_t>& bytes, bool set_byte_order)
    : Payload(make_shared<ContentFormat>(format_type_index), bytes,
          set_byte_order) {}

Payload::Payload(
    const ContentFormatPtr& content_format, const vector<uint8_t>& bytes, bool set_byte_order)
    : format_type_(content_format) {
  if (set_byte_order) {
    byte_pack_ = setByteOrder(bytes, ByteOrder::NetworkByteOrder);
  } else {
    byte_pack_ = bytes;
  }
}

ContentFormatPtr Payload::getContentFormat() const { return format_type_; }

vector<uint8_t> Payload::encode() const { return getBytes(true); }

vector<uint8_t> Payload::getBytes(bool as_nbo) const {
  if (as_nbo) {
    return setByteOrder(byte_pack_, ByteOrder::NetworkByteOrder);
  } else {
    return byte_pack_;
  }
}

bool operator==(const Payload& lhs, const Payload& rhs) {
  return (
      lhs.format_type_ == rhs.format_type_ && lhs.byte_pack_ == rhs.byte_pack_);
}
} // namespace CoAP

namespace std {
size_t hash<CoAP::Payload>::operator()(const CoAP::Payload& value) const {
  size_t format_hash = value.getContentFormat()->getIndex();
  size_t payload_hash = hash<vector<uint8_t>>{}(value.getBytes());
  size_t format_hash_offset = value.getBytes().size() + 2;
  return (format_hash << format_hash_offset | payload_hash);
}
} // namespace std