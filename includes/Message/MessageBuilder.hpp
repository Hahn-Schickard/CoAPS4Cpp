#ifndef __COAP_MESSAGE_BUILDER_HPP
#define __COAP_MESSAGE_BUILDER_HPP

#include "Message.hpp"
#include "Nonempty_Pointer/NonemptyPtr.hpp"

namespace CoAP {
/**
 * @addtogroup CoAP_Message
 * @{
 */

/**
 * @brief CoAP Message Builder
 *
 * Simplifies CoAP Message creation from user values as well as ensures that
 * resulting message has all of the necessary values.
 *
 */
struct MessageBuilder {
  using NonemptyTokenPtr = NonemptyPointer::NonemptyPtr<TokenPtr>;
  using NonemptyHeaderPtr = NonemptyPointer::NonemptyPtr<HeaderPtr>;
  using NonemptyPayloadPtr = NonemptyPointer::NonemptyPtr<PayloadPtr>;

  /**
   * @brief Assigns the bare minimum CoAP Message information
   *
   * @param address_ip
   * @param address_port
   */
  MessageBuilder(const std::string& address_ip, unsigned int address_port);

  /**
   * @brief Generates and asssings a random size and value CoAP Token. Overrides
   * any previous Token, that might have been assigned
   *
   * @see Token(bool)
   *
   * @param allow_zero_sized
   * @return NonemptyTokenPtr - Generated Token
   */
  NonemptyTokenPtr addToken(bool allow_zero_sized = false);

  /**
   * @brief Generates and asssings a random CoAP Token based on a given token
   * size value. Overrides any previous Token, that might have been assigned
   *
   * @param token_size
   * @return NonemptyTokenPtr - Generated Token
   */
  NonemptyTokenPtr addToken(Token::TokenSize token_size);

  /**
   * @brief Assigns a given CoAP Token to the message. Overrides any previous
   * Token, that might have been assigned
   *
   * @param token
   */
  void addToken(const NonemptyTokenPtr& token);

  /**
   * @brief Assigns a given CoAP Token to the message. Overrides any previous
   * Token, that might have been assigned
   *
   * @throws std::invalid_argument when given argument is a std::nullptr
   *
   * @param token
   */
  void addToken(const TokenPtr& token);

  /**
   * @brief Creates and assigns a CoAP Token to the message. Overrides any
   * previous Token, that might have been assigned
   *
   *
   * @attention Given byte array is assumed to be in Network Byte Order, and
   * thus is internally converted into Host Byte Order by the constructor,
   * @see Token(std::vector<uint8_t>)
   *
   * @param bytes
   * @return NonemptyTokenPtr - Converted Token
   */
  NonemptyTokenPtr addToken(const std::vector<uint8_t>& bytes);

  /**
   * @brief Assigns a given CoAP Header to the message. Overrides any previous
   * Header, that might have been assigned
   *
   * @param header
   */
  void addHeader(const NonemptyHeaderPtr& header);

  /**
   * @brief Assigns a given CoAP Header to the message.  Overrides any previous
   * Header, that might have been assigned
   *
   * @throws std::invalid_argument when given argument is a std::nullptr
   *
   * @param header
   */
  void addHeader(const HeaderPtr& header);

  /**
   * @brief Creates and assigns a CoAP Header to the message based on a
   * previously assigned CoAP Token. Overrides any previous Header, that might
   * have been assigned
   *
   * @see Header(MessageType, uint8_t, CodeType)
   * @throws std::runtime_error if no CoAP Token has been assigned
   *
   * @param type
   * @param code_type
   * @return NonemptyHeaderPtr - Created Header
   */
  NonemptyHeaderPtr addHeader(MessageType type, CodeType code_type);

  /**
   * @brief Creates and assigns a CoAP Header with a given token size to to
   * the message. Overrides any previous Header, that might have been assigned.
   * Generates and overides any existing Token with a new Token based on a given
   * token size
   *
   * @see Header(MessageType, uint8_t, CodeType)
   *
   * @param type
   * @param code_type
   * @param token_size
   * @return NonemptyHeaderPtr - Created Header
   */
  NonemptyHeaderPtr addHeader(
      MessageType type, CodeType code_type, Token::TokenSize token_size);

  /**
   * @brief Creates and assigns a CoAP Header with a given message id. Overrides
   * any previous Header, that might have been assigned.
   *
   * @see Header(MessageType, uint8_t, CodeType, uint16_t);
   * @throws std::runtime_error if no CoAP Token has been assigned
   *
   * @param type
   * @param code_type
   * @param message_id
   * @return NonemptyHeaderPtr - Created Header
   */
  NonemptyHeaderPtr addHeader(
      MessageType type, CodeType code_type, uint16_t message_id);

  /**
   * @brief Creates and assigns a CoAP Header with a given message id and token
   * size to the message. Overrides any previous Header, that might have been
   * assigned. Generates and overides any existing Token with a new Token based
   * on a given token size
   *
   * @see Header(MessageType, uint8_t, CodeType, uint16_t)
   *
   * @param type
   * @param code_type
   * @param message_id
   * @param token_size
   * @return NonemptyHeaderPtr - Created Header
   */
  NonemptyHeaderPtr addHeader(MessageType type, CodeType code_type,
      uint16_t message_id, Token::TokenSize token_size);

  /**
   * @brief Assigns a given CoAP Option pack to the message. Does NOT overide
   * previous assigned Options pack
   *
   * @param options
   */
  void addOptions(const Options& options);

  /**
   * @brief Expands current CoAP Option pack by creating a new CoAP option based
   * on a given option number and assigns it a string value
   *
   * @see build(OptionNumber, std::string);
   *
   * @param option_number
   * @param value
   * @return OptionPtr - Created Option
   */
  OptionPtr addOption(OptionNumber option_number, const std::string& value);

  /**
   * @brief Expands current CoAP Option pack by creating a new CoAP option based
   * on a given option number and assigns it a opaque value
   *
   * @see build(OptionNumber, std::vector<uint8_t>);
   *
   * @param option_number
   * @param value
   * @return OptionPtr - Created Option
   */
  OptionPtr addOption(
      OptionNumber option_number, const std::vector<uint8_t>& value);

  /**
   * @brief Expands current CoAP Option pack by creating a new CoAP option based
   * on a given option number and assigns it an unsigned integer value
   *
   * @see build(OptionNumber, size_t);
   *
   * @param option_number
   * @param value
   * @return OptionPtr - Created Option
   */
  OptionPtr addOption(OptionNumber option_number, size_t value);

  /**
   * @brief Expands current CoAP Option pack by creating a new CoAP option based
   * on a given option number and assigns it a OptionPtr value
   *
   * @see build(OptionNumber, OptionPtr);
   *
   * @param option_number
   * @param value
   * @return OptionPtr - Created Option
   */
  OptionPtr addOption(OptionNumber option_number, const OptionPtr& value);

  /**
   * @brief Expands current CoAP Option pack with a given Option
   *
   * @param value
   */
  void addOption(const OptionPtr& value);

  /**
   * @brief Resets currently assigned CoAp Options to an empty CoAP Option pack
   *
   */
  void resetOptions();

  /**
   * @brief Assigns a given CoAP Payload to the message. Overrides any previous
   * Payload, that might have been assigned
   *
   * @param payload
   */
  void addPayload(const NonemptyPayloadPtr& payload);

  /**
   * @brief Assigns a given CoAP Payload to the message. Overrides any previous
   * Payload, that might have been assigned
   *
   * @throws std::invalid_argument when given argument is a std::nullptr
   *
   * @param payload
   */
  void addPayload(const PayloadPtr& payload);

  /**
   * @brief Creates and assigns a CoAP Payload to the message. Overrides any
   * previous Payload, that might have been assigned
   *
   * @see Payload(uint16_t, std::vector<uint8_t>, bool)
   *
   * @param format_type_index
   * @param bytes
   * @param set_byte_order
   * @return NonemptyPayloadPtr - Encoded Payload
   */
  NonemptyPayloadPtr addPayload(uint16_t format_type_index,
      const std::vector<uint8_t>& bytes, bool set_byte_order = true);

  /**
   * @brief Creates and assigns a CoAP Payload to the message. Overrides any
   * previous Payload, that might have been assigned
   *
   * @see Payload(ContentFormatPtr, std::vector<uint8_t>, bool)
   *
   * @param content_format
   * @param bytes
   * @param set_byte_order
   * @return NonemptyPayloadPtr - Encded Payload
   */
  NonemptyPayloadPtr addPayload(const ContentFormatPtr& content_format,
      const std::vector<uint8_t>& bytes, bool set_byte_order = true);

  /**
   * @brief Creates a CoAP Message based on assigned parts from add*(...) calls
   * and resets all of the parts. DTor should be called after this method
   *
   * @see Message(std::string, unsigned int, TokenPtr, HeaderPtr, Options,
   * PayloadPtr)
   *
   * @throws std::runtime_error if no CoAP Header was assigned
   *
   * @return MessagePtr
   */
  MessagePtr getResult();

private:
  std::string ip_;
  unsigned int port_;
  TokenPtr token_;
  HeaderPtr header_;
  Options options_;
  PayloadPtr payload_;
};
/** @}*/
} // namespace CoAP
#endif //__COAP_MESSAGE_BUILDER_HPP