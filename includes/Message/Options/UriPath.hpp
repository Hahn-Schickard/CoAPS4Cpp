#ifndef __COAP_OPTION_URI_PATH_DEFINITION_HPP
#define __COAP_OPTION_URI_PATH_DEFINITION_HPP

#include "Option.hpp"

#include <string>

namespace CoAP {
/**
 * @addtogroup CoAP_Options
 * @{
 */

/**
 * @brief Specifies one segment of the absolute path to the resource
 *
 */
class UriPath : public Option {
  std::string value_;

public:
  /**
   * @brief Creates an empty instance
   *
   */
  UriPath();

  /**
   * @brief Uses a given string value as a a URI segment
   *
   * @throws std::overflow_error if string exceeds 255 bytes
   *
   * @param value
   */
  UriPath(const std::string& value);

  std::vector<uint8_t> encode() const final;
  std::string getValueAsString() const final;

  std::string getValue() const;
};
/** @}*/
} // namespace CoAP
#endif //__COAP_OPTION_URI_PATH_DEFINITION_HPP