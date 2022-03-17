#ifndef __COAP_TOKEN_DEFINITION_HPP
#define __COAP_TOKEN_DEFINITION_HPP

#include <cstdint>
#include <memory>
#include <vector>

namespace CoAP {
/**
 * @addtogroup CoAP_Message
 * @{
 */

class Token {
public:
  /**
   * @brief Specifies all viable Token Sizes in bytes
   *
   */
  enum class TokenSize : uint8_t { _0 = 0, _1, _2, _3, _4, _5, _6, _7, _8 = 8 };

  /**
   * @brief Creates a new random size and value Message Token
   *
   */
  Token();

  /**
   * @brief Generates a randomized Message Token, based on a given token size
   *
   * @param token_size
   */
  Token(TokenSize token_size);

  /**
   * @brief Creates a Message Token, based on a given byte array
   *
   * @attention Given byte array order is assumed to be in Network Byte Order
   * (MSB First) and is thus internally converted into Host Byte Order
   *
   * @throws std::overflow_error if given byte array is larger than 8
   *
   * @param bytes
   * @param set_byte_order
   */
  Token(std::vector<uint8_t> bytes);

  std::vector<uint8_t> encode() const;

  /**
   * @brief Get Message Token as a byte array
   *
   *
   * @param as_nbo - if true, converts byte array from Host Byte Order into
   * Network Byte Order
   * @return std::vector<uint8_t>
   */
  std::vector<uint8_t> getBytes(bool as_nbo = false) const;

  std::string hexify() const;
  size_t hash() const;
  uint8_t size() const;
  TokenSize tokenSize() const;

private:
  std::vector<uint8_t> bytes_; // Saved in to Host Byte Order
};

using TokenPtr = std::shared_ptr<Token>;
/** @}*/
} // namespace CoAP

namespace std {
/**
 * @ingroup  CoAP_Message
 */
template <> struct hash<CoAP::Token> {
  size_t operator()(CoAP::Token &value) const;
};
} // namespace std
#endif //__COAP_TOKEN_DEFINITION_HPP