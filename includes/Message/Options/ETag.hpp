#ifndef __COAP_OPTION_ETAG_DEFINITION_HPP
#define __COAP_OPTION_ETAG_DEFINITION_HPP

#include "Option.hpp"

#include <string>

namespace CoAP {
class ETag : public Option {
  std::vector<uint8_t> value_;

public:
  ETag();

  ETag(std::vector<uint8_t> value);

  std::vector<uint8_t> encode() final;
  std::string getValueAsString() final;

  std::vector<uint8_t> getValue();
};

} // namespace CoAP

#endif //__COAP_OPTION_ETAG_DEFINITION_HPP