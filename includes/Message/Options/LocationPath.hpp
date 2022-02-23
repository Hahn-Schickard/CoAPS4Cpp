#ifndef __COAP_OPTION_LOCATION_PATH_DEFINITION_HPP
#define __COAP_OPTION_LOCATION_PATH_DEFINITION_HPP

#include "Option.hpp"

#include <string>

namespace CoAP {
class LocationPath : public Option {
  std::string value_;

public:
  LocationPath();
  LocationPath(std::string value);

  std::vector<uint8_t> encode() final;
  std::string getValueAsString() final;

  std::string getValue();
};
} // namespace CoAP

#endif //__COAP_OPTION_LOCATION_PATH_DEFINITION_HPP