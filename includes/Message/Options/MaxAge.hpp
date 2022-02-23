#ifndef __COAP_OPTION_MAX_AGE_DEFINITION_HPP
#define __COAP_OPTION_MAX_AGE_DEFINITION_HPP

#include "Option.hpp"

#include <cstdint>
#include <string>

namespace CoAP {
class MaxAge : public Option {
  uint32_t value_;

public:
  MaxAge();

  MaxAge(uint32_t value);

  MaxAge(std::vector<uint8_t> value);

  std::vector<uint8_t> encode() final;
  std::string getValueAsString() final;

  uint64_t getValue();
};
} // namespace CoAP

#endif //__COAP_OPTION_MAX_AGE_DEFINITION_HPP