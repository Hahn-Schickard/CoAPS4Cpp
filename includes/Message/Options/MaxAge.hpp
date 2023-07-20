#ifndef __COAP_OPTION_MAX_AGE_DEFINITION_HPP
#define __COAP_OPTION_MAX_AGE_DEFINITION_HPP

#include "Option.hpp"

#include <cstdint>
#include <string>

namespace CoAP {
/**
 * @addtogroup CoAP_Options
 * @{
 */

/**
 * @brief Indicates the maximum time a response may be cached before it is
 * considered not fresh
 *
 */
class MaxAge : public Option {
  uint32_t value_;

public:
  /**
   * @brief Sets the maximum message age to 60 seconds
   *
   */
  MaxAge();

  /**
   * @brief Sets the maximum message age to a given value of seconds
   *
   * @param value - maximum age of a message in seconds
   */

  MaxAge(size_t value);

  /**
   * @brief Converts an array of bytes to a uint32_t that will be used as a max
   * age value
   *
   * @attention Given byte array is assumed to be already set in host byte order
   *
   * @throws std::overflow_error if a given byte array exceeds sizeof(uint32_t)
   *
   * @param bytes
   */
  MaxAge(const std::vector<uint8_t>& value);

  std::vector<uint8_t> encode() const final;
  std::string getValueAsString() const final;

  uint32_t getValue() const;
};
/** @}*/
} // namespace CoAP
#endif //__COAP_OPTION_MAX_AGE_DEFINITION_HPP