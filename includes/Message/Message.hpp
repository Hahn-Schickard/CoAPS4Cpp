#ifndef __COAP_MESSAGE_DEFINITION_HPP
#define __COAP_MESSAGE_DEFINITION_HPP

#include "Header.hpp"
#include "Option.hpp"
#include "Payload.hpp"
#include "Token.hpp"

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace CoAP {
/**
 * @defgroup CoAP_Message Message Definitions
 * Contains all of the definitions that model a CoAP Datagram as defined in
 * RFC7252 and it's companion standards as well as utility functions to simplify
 * working with modeled entities
 * @addtogroup CoAP_Message
 * @{
 */

/**
 * @brief Models CoAP Datagram as defined in RFC7252.
 *
 * @see https://datatracker.ietf.org/doc/html/rfc7252#section-3
 *
 */
struct Message {
  Message() = default;
  Message(const std::string& address_ip, unsigned int address_port,
      const HeaderPtr& header);
  Message(const std::string& address_ip, unsigned int address_port,
      const TokenPtr& token, const HeaderPtr& header, const Options& options,
      const PayloadPtr& payload);

  /**
   * @brief Creates a udp datagram from the current message, byte order is set
   * to Network Bye Order (MSB first)
   *
   * @return std::vector<uint8_t>
   */

  std::vector<uint8_t> toPacket() const;

  /**
   * @brief Converts udp datagram into a hex string
   *
   * @return std::string
   */
  std::string toHexString() const;

  /**
   * @brief Calculates a hash based on address and header and token
   *
   * @return size_t
   */
  size_t hash() const;

  std::string getAddressIP() const;
  unsigned int getAddressPort() const;
  HeaderPtr getHeader() const;
  TokenPtr getToken() const;
  Options getOptions() const;
  PayloadPtr getPayload() const;
  size_t size() const;

  friend bool operator==(const Message& lhs, const Message& rhs);
  friend bool operator<(const Message& lhs, const Message& rhs);

private:
  std::string address_ip_ = std::string();
  unsigned int address_port_ = 0;
  TokenPtr token_;
  HeaderPtr header_;
  Options options_;
  PayloadPtr payload_;
};

using MessagePtr = std::shared_ptr<Message>;
/** @}*/
} // namespace CoAP

namespace std {
/**
 * @ingroup  CoAP_Message
 */
template <> struct hash<CoAP::Message> {
  size_t operator()(const CoAP::Message& value) const;
};
} // namespace std
#endif //__COAP_MESSAGE_DEFINITION_HPP