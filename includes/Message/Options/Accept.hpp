#ifndef __COAP_OPTION_ACCEPT_DEFINITION_HPP
#define __COAP_OPTION_ACCEPT_DEFINITION_HPP

#include "ContentFormat.hpp"
#include "Option.hpp"

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace CoAP {
/**
 * @addtogroup CoAP_Options
 * @{
 */

/**
 * @brief Indicates a Content-Format that is acceptable to the client
 *
 */
class Accept : public Option {
  ContentFormatPtr value_;

public:
  /**
   * @brief Sets acceptable content format as Plain-Text
   *
   */
  Accept();

  /**
   * @brief Uses given ContentFormatPtr as acceptable content format
   *
   * @param format_type
   */
  Accept(const ContentFormatPtr& format_type);

  /**
   * @brief Sets acceptable content format based on a given index.
   *
   * @see SupportedContentFormats::getSupportedContentFormat() for supported
   * values
   *
   * @param value
   */
  Accept(size_t content_format_index);

  /**
   * @brief Converts an array of bytes to a uint16_t that will be uses as
   * content format index
   *
   * If a given byte array is empty, defaults to Plain-Text, @see
   * ContentFormat()
   *
   * @attention Given byte array is assumed to be already set in host byte order
   *
   * @throws std::overflow_error if byte array is empty or is more than 2 bytes
   *
   * @param bytes
   */
  Accept(const std::vector<uint8_t>& bytes);

  std::vector<uint8_t> encode() const final;
  std::string getValueAsString() const final;

  ContentFormatPtr getValue() const;

  friend bool operator==(const Accept& lhs, const Accept& rhs);
};
/** @}*/
} // namespace CoAP
#endif //__COAP_OPTION_ACCEPT_DEFINITION_HPP