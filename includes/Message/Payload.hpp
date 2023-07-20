#ifndef __COAP_MESSAGE_PAYLOAD_HPP
#define __COAP_MESSAGE_PAYLOAD_HPP

#include "ContentFormat.hpp"

#include <string>
#include <vector>

namespace CoAP {
/**
 * @addtogroup CoAP_Message
 * @{
 */

/**
 * @brief Models CoAP Message Payload
 *
 * Internal byte array is assumed to be set to Network Byte Order
 *
 */
struct Payload {
  Payload() = default;
  /**
   * @brief Creates message payload based on given content format index and
   * a given byte array.
   *
   * @attention Given byte array order will be set internally to Network Byte
   * Order (MSB First) when set_byte_order is set to true, only set this to
   * false when your given byte array is already set to Network Byte Order!
   *
   * @param format_type_index - CoAP content format option index
   * @param bytes - byte array of a given order
   * @param set_byte_order - controls if given byte array is reordered
   */
  Payload(uint16_t format_type_index, const std::vector<uint8_t>& bytes,
      bool set_byte_order = true);

  /**
   * @brief Creates message payload based on given content format option and
   * a given byte array.
   *
   * @attention Given byte array order will be set internally to Network Byte
   * Order (MSB First) when set_byte_order is set to true, only set this to
   * false when your given byte array is already set to Network Byte Order!
   *
   * @param format_type_index - CoAP content format option index
   * @param bytes - byte array of a given order
   * @param set_byte_order - if true, converts byte array from Network Byte
   * Order into Host Byte Order
   */
  Payload(const ContentFormatPtr& content_format,
      const std::vector<uint8_t>& bytes, bool set_byte_order = true);

  ContentFormatPtr getContentFormat() const;

  std::vector<uint8_t> encode() const;

  /**
   * @brief Get Message Payload as a byte array
   *
   * @attention if set_byte_order is set to true, resulting byte array will be
   * converted from Network Byte Order (MSB First) into Host Byte Order, which
   * might be LSB or MSB first, depending on the host machine architecture
   *
   * @param set_byte_order - if true, converts byte array from Network Byte
   * Order into Host Byte Order
   * @return std::vector<uint8_t>
   */
  std::vector<uint8_t> getBytes(bool as_nbo = false) const;

  friend bool operator==(const Payload& lhs, const Payload& rhs);

private:
  ContentFormatPtr format_type_;
  std::vector<uint8_t> byte_pack_;
};

using PayloadPtr = std::shared_ptr<Payload>;
/** @}*/
} // namespace CoAP

namespace std {
/**
 * @ingroup  CoAP_Message
 */
template <> struct hash<CoAP::Payload> {
  size_t operator()(const CoAP::Payload& value) const;
};
} // namespace std
#endif //__COAP_MESSAGE_PAYLOAD_HPP