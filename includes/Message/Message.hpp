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
using Options = std::vector<OptionPtr>;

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
  bool operator+=(std::vector<uint8_t> token);

  /**
   * @brief Adds a given CoAP Option pack to the message if none exists.
   *
   * @param options
   * @return true - option pack was added to the message
   * @return false - option pack was not added, since one already exists
   */
  bool operator+=(Options options);

  /**
   * @brief Adds a given Payload to the message if none exists
   *
   * @param payload
   * @return true - payload was added to the message
   * @return false - payload was not added, since one already exists
   */
  bool operator+=(PayloadPtr payload);

  /**
   * @brief Creates a udp datagram from the current message
   *
   * @return std::vector<uint8_t>
   */
  std::vector<uint8_t> toPacket();

  /**
   * @brief Calculates a hash based on address and header information
   *
   * @return size_t
   */
  size_t hash() const;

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
} // namespace CoAP

namespace std {
template <> struct hash<CoAP::Message> {
  size_t operator()(const CoAP::Message &value) const;
};
} // namespace std

#endif //__COAP_MESSAGE_DEFINITION_HPP