#ifndef __COAP_OPTION_LOCATION_PATH_DEFINITION_HPP
#define __COAP_OPTION_LOCATION_PATH_DEFINITION_HPP

#include "Option.hpp"

#include <string>

namespace CoAP {
/**
 * @addtogroup CoAP_Options
 * @{
 */

/**
 * @brief Specifies one segment of the absolute path to the resource.
 *
 */
class LocationPath : public Option {
  std::string value_;

public:
  /**
   * @brief Creates an empty instance
   *
   */
  LocationPath();

  /**
   * @brief Uses a given string as a location path
   *
   * @throws std::invalid_argument if a given value is equal to "." or ".."
   * @throws std::overflow_error if a given string exceeds 255 bytes
   *
   * @param value
   */
  LocationPath(const std::string& value);

  std::vector<uint8_t> encode() const final;
  std::string getValueAsString() const final;

  std::string getValue() const;
};
/** @}*/
} // namespace CoAP
#endif //__COAP_OPTION_LOCATION_PATH_DEFINITION_HPP