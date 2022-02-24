#ifndef __COAP_OPTION_SIZE1_DEFINITION_HPP
#define __COAP_OPTION_SIZE1_DEFINITION_HPP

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
 * @brief Indicates the resource representation size in a request.
 *
 */
class Size1 : public Option {
  uint32_t value_;

public:
  /**
   * @brief Sets resource representation size to 0
   *
   */
  Size1();

  /**
   * @brief Uses a given uint32_t as a resource representation size
   *
   * @param value
   */
  Size1(uint32_t value);

  /**
   * @brief Converts an array of bytes to a uint32_t that will be used as a max
   * age value
   *
   * @attention Given byte array is assumed to be already set in host byte order
   *
   * @throws std::overflow_error if a given byte array exceeds 4 bytes
   *
   * @param bytes
   */
  Size1(std::vector<uint8_t> value);

  std::vector<uint8_t> encode() final;
  std::string getValueAsString() final;

  uint32_t getValue();
};
/** @}*/
} // namespace CoAP
#endif //__COAP_OPTION_SIZE1_DEFINITION_HPP