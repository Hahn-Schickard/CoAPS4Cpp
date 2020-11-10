#include "PayloadFormat.hpp"
#include "../Utilities/Hashers.hpp"

namespace CoAP {

PayloadFormat::PayloadFormat() : PayloadFormat(ContentFormat()) {}

PayloadFormat::PayloadFormat(uint16_t format_type)
    : PayloadFormat(ContentFormat(format_type)) {}

PayloadFormat::PayloadFormat(ContentFormat format_type)
    : format_type_(format_type) {}

ContentFormat PayloadFormat::getContentFormatType() { return format_type_; }

bool operator==(PayloadFormat &lhs, PayloadFormat &rhs) {
  return (lhs.format_type_ == rhs.format_type_ &&
          lhs.getBytes() == rhs.getBytes());
}
} // namespace CoAP

namespace std {
size_t hash<CoAP::PayloadFormat>::operator()(CoAP::PayloadFormat &value) const {
  return hash<vector<uint8_t>>{}(value.getBytes());
}
} // namespace std
