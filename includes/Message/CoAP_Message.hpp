#ifndef __COAP_MESSAGE_DEFINITION_HPP
#define __COAP_MESSAGE_DEFINITION_HPP

#include "CoAP_Header.hpp"
#include "CoAP_Option.hpp"
#include "CoAP_Payload.hpp"

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace CoAP {
using Options = std::vector<OptionPtr>;

struct Message {
  Message();
  Message(std::string receiver_ip, unsigned int receiver_port,
          std::vector<uint8_t> udp_datagram);
  Message(std::string receiver_ip, unsigned int receiver_port,
          Header header_data);
  Message(std::string receiver_ip, unsigned int receiver_port,
          Header header_data, std::vector<uint8_t> token);
  Message(std::string receiver_ip, unsigned int receiver_port,
          Header header_data, Options options, PayloadPtr body);
  Message(std::string receiver_ip, unsigned int receiver_port,
          Header header_data, std::vector<uint8_t> token, Options options,
          PayloadPtr body);

  std::vector<uint8_t> toPacket() const;

  std::string getReceiverIP() const;
  unsigned int getReceiverPort() const;
  const Header getHeader() const;
  std::vector<uint8_t> getToken() const;
  Options getOptions() const;
  PayloadPtr getPayload() const;

  friend bool operator==(const Message &lhs, const Message &rhs);
  friend bool operator!=(const Message &lhs, const Message &rhs);

private:
  std::string receiver_ip_;
  unsigned int receiver_port_;
  Header header_;
  std::vector<uint8_t> token_;
  Options options_;
  PayloadPtr payload_;
};
} // namespace CoAP

namespace std {
template <> struct hash<CoAP::Message> {
  size_t operator()(const CoAP::Message &value) const;
};
} // namespace std

#endif //__COAP_MESSAGE_DEFINITION_HPP