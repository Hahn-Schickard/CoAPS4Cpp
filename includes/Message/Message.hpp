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

  bool operator+=(std::vector<uint8_t> token);
  bool operator+=(Options options);
  bool operator+=(PayloadPtr payload);

  std::vector<uint8_t> toPacket();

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