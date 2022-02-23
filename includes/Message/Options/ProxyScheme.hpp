#ifndef __COAP_OPTION_PROXY_SCHEME_DEFINITION_HPP
#define __COAP_OPTION_PROXY_SCHEME_DEFINITION_HPP

#include "Option.hpp"

#include <string>

namespace CoAP {
class ProxyScheme : public Option {
  std::string value_;

public:
  ProxyScheme();
  ProxyScheme(std::string value);

  std::vector<uint8_t> encode() final;
  std::string getValueAsString() final;

  std::string getValue();
};
} // namespace CoAP

#endif //__COAP_OPTION_PROXY_SCHEME_DEFINITION_HPP