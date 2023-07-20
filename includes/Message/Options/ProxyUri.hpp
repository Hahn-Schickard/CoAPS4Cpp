#ifndef __COAP_OPTION_PROXY_URI_DEFINITION_HPP
#define __COAP_OPTION_PROXY_URI_DEFINITION_HPP

#include "Option.hpp"

#include <string>

namespace CoAP {
/**
 * @addtogroup CoAP_Options
 * @{
 */

/**
 * @brief Used to make a request to a forward-proxy.
 *
 * The option value is an absolute-URI in string fromat, @see
 * https://datatracker.ietf.org/doc/html/rfc3986#section-4.3
 *
 * @see https://datatracker.ietf.org/doc/html/rfc7252/#section-5.7
 *
 */
class ProxyUri : public Option {
  std::string value_;

public:
  /**
   * @brief Sets the proxy URI to "coap://localhost"
   *
   */
  ProxyUri();

  /**
   * @brief Uses a given string value as a proxy URI
   *
   * @throws std::underflow_error if a given string is less than 1 byte in size
   * @throws std::overflow_error if a given string exceeds 1034 bytes
   *
   * @param value
   */
  ProxyUri(const std::string& value);

  std::vector<uint8_t> encode() const final;
  std::string getValueAsString() const final;

  std::string getValue() const;
};
/** @}*/
} // namespace CoAP
#endif //__COAP_OPTION_PROXY_URI_DEFINITION_HPP