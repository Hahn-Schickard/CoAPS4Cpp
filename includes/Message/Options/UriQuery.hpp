#ifndef __COAP_OPTION_URI_QUERY_DEFINITION_HPP
#define __COAP_OPTION_URI_QUERY_DEFINITION_HPP

#include "Option.hpp"

#include <string>

namespace CoAP {
/**
 * @addtogroup CoAP_Options
 * @{
 */

/**
 * @brief  Specifies one argument parameterizing the resource
 *
 */
class UriQuery : public Option {
  std::string value_;

public:
  /**
   * @brief Creates an empty instance
   *
   */
  UriQuery();

  /**
   * @brief Uses a given string value as a a URI argument
   *
   * @throws std::overflow_error if string exceeds 255 bytes
   *
   * @param value
   */
  UriQuery(const std::string& value);

  std::vector<uint8_t> encode() const final;
  std::string getValueAsString() const final;

  std::string getValue() const;
};
/** @}*/
} // namespace CoAP
#endif //__COAP_OPTION_URI_QUERY_DEFINITION_HPP