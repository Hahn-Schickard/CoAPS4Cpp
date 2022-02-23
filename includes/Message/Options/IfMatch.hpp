#ifndef __COAP_OPTION_IF_MATCH_DEFINITION_HPP
#define __COAP_OPTION_IF_MATCH_DEFINITION_HPP

#include "Option.hpp"

#include <string>

namespace CoAP {
class IfMatch : public Option {
  std::vector<uint8_t> value_;

public:
  IfMatch();

  IfMatch(std::vector<uint8_t> value);

  std::vector<uint8_t> encode() final;
  std::string getValueAsString() final;

  std::vector<uint8_t> getValue() override;
  std::string getAsString() override;
};
} // namespace CoAP
#endif //__COAP_OPTION_IF_MATCH_DEFINITION_HPP