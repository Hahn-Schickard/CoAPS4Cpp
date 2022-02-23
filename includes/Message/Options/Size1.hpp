#ifndef __COAP_OPTION_SIZE1_DEFINITION_HPP
#define __COAP_OPTION_SIZE1_DEFINITION_HPP

#include "Option.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace CoAP {
class Size1 : public Option {
  uint32_t value_;

public:
  Size1();

  Size1(uint32_t value);

  Size1(std::vector<uint8_t> value);

  std::vector<uint8_t> encode() final;
  std::string getValueAsString() final;

  uint32_t getValue();
};

} // namespace CoAP

#endif //__COAP_OPTION_SIZE1_DEFINITION_HPP