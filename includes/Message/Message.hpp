#ifndef __COAP_MESSAGE_DEFINITION_HPP
#define __COAP_MESSAGE_DEFINITION_HPP

#include "Header.hpp"
#include "Option.hpp"
#include "Payload.hpp"

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace CoAP {

/**
 * @brief Specifies all viable Token Sizes in bytes
 *
 */
enum class TokenSize : uint8_t { _0 = 0, _1, _2, _3, _4, _5, _6, _7, _8 = 8 };

/**
 * @brief Models CoAP Datagram as defined in RFC7252.
 *
 * @see https://datatracker.ietf.org/doc/html/rfc7252#section-3
 *
 */
class Message {
  std::string address_ip_ = std::string();
  unsigned int address_port_ = 0;
  HeaderPtr header_;
  std::vector<uint8_t> token_;
  Options options_;
  PayloadPtr payload_;

public:
  Message() = default;
  Message(std::string address_ip, unsigned int address_port, HeaderPtr header);

  /**
   * @brief Adds a given Token vector to the message if none exists.
   *
   * @param token
   * @return true - token was added to the message
   * @return false - token was not added, since one already exists
   */
  Message &operator+=(std::vector<uint8_t> token);

  /**
   * @brief Adds a given CoAP Option pack to the message if none exists.
   *
   * @param options
   * @return true - option pack was added to the message
   * @return false - option pack was not added, since one already exists
   */
  Message &operator+=(Options options);

  /**
   * @brief Adds a given Payload to the message if none exists
   *
   * @param payload
   * @return true - payload was added to the message
   * @return false - payload was not added, since one already exists
   */
  Message &operator+=(PayloadPtr payload);

  /**
   * @brief Creates a udp datagram from the current message
   *
   * @return std::vector<uint8_t>
   */
  std::vector<uint8_t> toPacket();

  /**
   * @brief Converts udp datagram into a hex string
   *
   * @return std::string
   */
  std::string toHexString();

  /**
   * @brief Generates a randomized Token ID based on a given size
   *
   * @param token_size
   */
  void generateToken(TokenSize token_size = TokenSize::_8);

  /**
   * @brief Calculates a hash based on address and header and token
   *
   * @return size_t
   */
  size_t hash() const;

  /**
   * @brief Calculates the hash of current Message Token.
   *
   * @return size_t
   */
  size_t getTokenHash() const;

  /**
   * @brief Converts Token vector into a human readable Hex String.
   * Used for logging purposes.
   *
   * @return std::string
   */
  std::string getTokenAsHexString() const;

  /**
   * @brief Returns the current size of message in bytes
   *
   * @return size_t
   */
  size_t size();

  std::string getAddressIP() const;
  unsigned int getAddressPort() const;
  std::shared_ptr<Header> getHeader() const;
  std::vector<uint8_t> getToken() const;
  Options getOptions() const;
  PayloadPtr getPayload() const;

  friend bool operator==(const Message &lhs, const Message &rhs);
  friend bool operator<(const Message &lhs, const Message &rhs);
};

using MessagePtr = std::shared_ptr<Message>;

/**
 * @brief Converts given data buffer into a hex string
 *
 * @param data
 * @return std::string
 */
std::string hexify(std::vector<uint8_t> data);
} // namespace CoAP

namespace std {
template <> struct hash<CoAP::Message> {
  size_t operator()(const CoAP::Message &value) const;
};
} // namespace std

#endif //__COAP_MESSAGE_DEFINITION_HPP