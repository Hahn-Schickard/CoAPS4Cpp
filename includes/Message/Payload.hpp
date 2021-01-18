#ifndef __COAP_MESSAGE_PAYLOAD_HPP
#define __COAP_MESSAGE_PAYLOAD_HPP

#include "ContentFormat.hpp"

#include <string>
#include <vector>

namespace CoAP {

class Payload {
  ContentFormatPtr format_type_;
  std::vector<uint8_t> byte_pack_;

public:
  Payload() = default;
  Payload(uint16_t format_type_index, std::vector<uint8_t> bytes);

  ContentFormatPtr getContentFormat();
  std::vector<uint8_t> getBytes();

  friend bool operator==(Payload &lhs, Payload &rhs);
};

using PayloadPtr = std::shared_ptr<Payload>;
} // namespace CoAP

namespace std {
template <> struct hash<CoAP::Payload> {
  size_t operator()(CoAP::Payload &value) const;
};
} // namespace std

#endif //__COAP_MESSAGE_PAYLOAD_HPP