#ifndef __COAP_OPTION_URI_PORT_DEFINITION_HPP
#define __COAP_OPTION_URI_PORT_DEFINITION_HPP

#include "Option.hpp"

#include <cstdint>
#include <string>
#include <vector>

namespace CoAP {
/**
 * @addtogroup CoAP_Options
 * @{
 */

/**
 * @brief Specifies the transport-layer port number of the resource
 *
 */
class UriPort : public Option {
  uint16_t value_;

public:
  /**
   * @brief Sets the URI port value to 5683
   *
   */
  UriPort();

  /**
   * @brief Uses a given uint16_t as a URI port
   *
   * @param value
   */
  UriPort(uint16_t value);

  /**
   * @brief Converts an array of bytes to a uint16_t that will be uses as
   * content format index
   *
   * @attention Given byte array is assumed to be already set in host byte order
   *
   * @throws std::overflow_error if byte array is empty or is more than 2 bytes
   *
   * @param bytes
   */
  UriPort(std::vector<uint8_t> value);

  std::vector<uint8_t> encode() final;
  std::string getValueAsString() final;

  uint16_t getValue();
};
/** @}*/
} // namespace CoAP
#endif //__COAP_OPTION_URI_PORT_DEFINITION_HPP