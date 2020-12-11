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
  std::string address_ip_;
  unsigned int address_port_;
  Header header_;
  std::vector<uint8_t> token_;
  Options options_;
  PayloadPtr payload_;

public:
  Message();
  Message(std::string address_ip, unsigned int address_port,
          std::vector<uint8_t> udp_datagram);
  Message(std::string address_ip, unsigned int address_port,
          Header header_data);
  Message(std::string address_ip, unsigned int address_port, Header header_data,
          std::vector<uint8_t> token);
  Message(std::string address_ip, unsigned int address_port, Header header_data,
          Options options, PayloadPtr body);
  Message(std::string address_ip, unsigned int address_port, Header header_data,
          std::vector<uint8_t> token, Options options, PayloadPtr body);

  std::vector<uint8_t> toPacket() const;

  std::string getAddressIP() const;
  unsigned int getAddressPort() const;
  const Header getHeader() const;
  std::vector<uint8_t> getToken() const;
  Options getOptions() const;
  PayloadPtr getPayload() const;

  friend bool operator==(const Message &lhs, const Message &rhs);
  friend bool operator<(const Message &lhs, const Message &rhs);
};
} // namespace CoAP

namespace std {
template <> struct hash<CoAP::Message> {
  size_t operator()(const CoAP::Message &value) const;
};
} // namespace std

#endif //__COAP_MESSAGE_DEFINITION_HPP