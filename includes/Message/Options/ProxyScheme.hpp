#ifndef __COAP_OPTION_PROXY_SCHEME_DEFINITION_HPP
#define __COAP_OPTION_PROXY_SCHEME_DEFINITION_HPP

#include "Option.hpp"

#include <string>

namespace CoAP {
/**
 * @addtogroup CoAP_Options
 * @{
 */

/**
 * @brief Specifies URI Scheme when using forwarding proxy requests
 *
 * @see https://datatracker.ietf.org/doc/html/rfc7252/#section-5.7
 * @see https://www.iana.org/assignments/uri-schemes/uri-schemes.xhtml
 *
 */
class ProxyScheme : public Option {
  std::string value_;

public:
  /**
   * @brief Sets the proxy URI scheme to "coap"
   *
   */
  ProxyScheme();

  /**
   * @brief Uses a given string as a proxy URI scheme
   *
   * @throws std::underflow_error f a given string is less than 1 byte in size
   * @throws std::overflow_error if a given string exceeds 255 bytes
   *
   * @param value
   */
  ProxyScheme(const std::string& value);

  std::vector<uint8_t> encode() const final;
  std::string getValueAsString() const final;

  std::string getValue() const;
};
/** @}*/
} // namespace CoAP
#endif //__COAP_OPTION_PROXY_SCHEME_DEFINITION_HPP