#ifndef __COAP_MESSAGE_PAYLOAD_FORMAT_HPP
#define __COAP_MESSAGE_PAYLOAD_FORMAT_HPP

#include "ContentFormat.hpp"

#include <string>
#include <vector>

namespace CoAP {

class PayloadFormat {
  ContentFormat format_type_;

public:
  PayloadFormat();
  PayloadFormat(uint16_t format_type);
  PayloadFormat(ContentFormat format_type);

  virtual ~PayloadFormat() = default;

  ContentFormat getContentFormatType();

  friend bool operator==(PayloadFormat &lhs, PayloadFormat &rhs);

  virtual std::vector<uint8_t> getBytes() = 0;
  virtual std::string toString() = 0;
};
} // namespace CoAP

namespace std {
template <> struct hash<CoAP::PayloadFormat> {
  size_t operator()(CoAP::PayloadFormat &value) const;
};
} // namespace std

#endif //__COAP_MESSAGE_PAYLOAD_FORMAT_HPP