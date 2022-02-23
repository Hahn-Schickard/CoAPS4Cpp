#ifndef __COAP_OPTION_ACCEPT_DEFINITION_HPP
#define __COAP_OPTION_ACCEPT_DEFINITION_HPP

#include "ContentFormat.hpp"
#include "Option.hpp"

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace CoAP {
class Accept : public Option {
  ContentFormatPtr value_;

public:
  Accept();
  Accept(ContentFormatPtr format_type);
  Accept(uint16_t content_format_index);
  Accept(std::vector<uint8_t> bytes);

  std::vector<uint8_t> encode() final;
  std::string getValueAsString() final;

  ContentFormatPtr getValue();

  friend bool operator==(const Accept &lhs, const Accept &rhs);
};
} // namespace CoAP

#endif //__COAP_OPTION_ACCEPT_DEFINITION_HPP