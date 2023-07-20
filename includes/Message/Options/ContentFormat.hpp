#ifndef __COAP_OPTION_CONTENT_FORMAT_DEFINITION_HPP
#define __COAP_OPTION_CONTENT_FORMAT_DEFINITION_HPP

#include "Option.hpp"

#include <cstdint>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace CoAP {
/**
 * @addtogroup CoAP_Options
 * @{
 */

struct UnsupportedContentFormat : public std::domain_error {
  UnsupportedContentFormat(uint16_t format_id)
      : std::domain_error("Contet Format with index " +
                          std::to_string(format_id) + " is not supported!") {}
};

/**
 * @brief Indicates the representation format of the message payload
 *
 */
class ContentFormat : public Option {
  std::pair<uint16_t, std::string> value_;

public:
  /**
   * @brief Sets content format as Plain-Text
   *
   */
  ContentFormat();

  /**
   * @brief Converts an array of bytes to a uint16_t that will be uses as
   * content format index
   *
   * If given byte array is empty, defaults to Plain-Text
   *
   * @attention Given byte array is assumed to be already set in host byte order
   *
   * @throws std::overflow_error if byte array is more than 2 bytes
   *
   * @param bytes
   */
  ContentFormat(const std::vector<uint8_t>& value);

  /**
   * @brief Sets ContentFormat based on a content-format index.
   *
   * @see SupportedContentFormats::getSupportedContentFormat() for supported
   * values
   *
   * @param value
   */
  ContentFormat(size_t value);

  std::vector<uint8_t> encode() const final;
  std::string getValueAsString() const final;

  std::string getName() const;
  uint16_t getIndex() const;

  friend bool operator==(const ContentFormat &lhs, const ContentFormat &rhs);
  friend bool operator==(const std::shared_ptr<ContentFormat>& lhs,
                         const std::shared_ptr<ContentFormat>& rhs);
};

using ContentFormatPtr = std::shared_ptr<ContentFormat>;
/** @}*/
} // namespace CoAP
#endif //__COAP_OPTION_CONTENT_FORMAT_DEFINITION_HPP