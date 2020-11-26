#include "CoAP_Payload.hpp"
#include "Utilities/Hashers.hpp"

using namespace std;

namespace CoAP {
Payload::Payload(uint16_t format_type_index, vector<uint8_t> bytes)
    : format_type_(make_shared<ContentFormat>(format_type_index)),
      byte_pack_(move(bytes)) {}

ContentFormatPtr Payload::getContentFormatType() { return format_type_; }
vector<uint8_t> Payload::getBytes() { return byte_pack_; }

bool operator==(Payload &lhs, Payload &rhs) {
  return (lhs.format_type_ == rhs.format_type_ &&
          lhs.byte_pack_ == rhs.byte_pack_);
}

} // namespace CoAP

namespace std {
size_t hash<CoAP::Payload>::operator()(CoAP::Payload &value) const {
  size_t format_hash =
      value.getContentFormatType()->getContentFormatTypeIndex();
  size_t payload_hash = hash<vector<uint8_t>>{}(value.getBytes());
  size_t format_hash_offset = value.getBytes().size() + 2;
  return (format_hash << format_hash_offset | payload_hash);
}
} // namespace std