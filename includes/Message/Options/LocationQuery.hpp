#ifndef __COAP_OPTION_LOCATION_QUERY_DEFINITION_HPP
#define __COAP_OPTION_LOCATION_QUERY_DEFINITION_HPP

#include "Option.hpp"

#include <string>

namespace CoAP {
/**
 * @addtogroup CoAP_Options
 * @{
 */

/**
 * @brief Specifies one argument parameterizing the resource
 *
 */
class LocationQuery : public Option {
  std::string value_;

public:
  /**
   * @brief Creates an empty instance
   *
   */
  LocationQuery();

  /**
   * @brief Uses a given string as a location query
   *
   * @throws std::overflow_error if a given string exceeds 255 bytes
   *
   * @param value
   */
  LocationQuery(const std::string& value);

  std::vector<uint8_t> encode() const final;
  std::string getValueAsString() const final;

  std::string getValue() const;
};
/** @}*/
} // namespace CoAP
#endif //__COAP_OPTION_LOCATION_QUERY_DEFINITION_HPP