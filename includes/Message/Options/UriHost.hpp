#ifndef __COAP_OPTION_URI_HOST_DEFINITION_HPP
#define __COAP_OPTION_URI_HOST_DEFINITION_HPP

#include "Option.hpp"

#include <string>

namespace CoAP {
/**
 * @addtogroup CoAP_Options
 * @{
 */

/**
 * @brief Specifies the Internet host of the resource being requested
 *
 */
class UriHost : public Option {
  std::string value_;

public:
  /**
   * @brief Sets the host to "localhost"
   *
   */
  UriHost();

  /**
   * @brief Uses a given string value as a resource host
   *
   * @throws std::underflow_error if a given string is less than 1 byte in size
   * @throws std::overflow_error if a given string exceeds 255 bytes
   *
   * @param value
   */
  UriHost(const std::string& value);

  std::vector<uint8_t> encode() const final;
  std::string getValueAsString() const final;

  std::string getValue() const;
};
/** @}*/
} // namespace CoAP
#endif //__COAP_OPTION_URI_HOST_DEFINITION_HPP