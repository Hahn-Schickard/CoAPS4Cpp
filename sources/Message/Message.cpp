#include "Message.hpp"
#include "OptionBuilder.hpp"

#include "HSCUL/String.hpp"

#include <deque>

using namespace std;
using namespace HSCUL;
namespace CoAP {
static constexpr uint8_t PAYLOAD_MARKER = 0xFF;

Message::Message(std::string address_ip, unsigned int address_port,
                 HeaderPtr header)
    : address_ip_(address_ip), address_port_(address_port), header_(header) {}

Message::Message(std::string address_ip, unsigned int address_port,
                 TokenPtr token, HeaderPtr header, Options options,
                 PayloadPtr payload)
    : address_ip_(address_ip), address_port_(address_port), token_(token),
      header_(header), options_(options), payload_(payload) {}

vector<uint8_t> Message::toPacket() {
  auto result = header_->toPacket();

  if ((header_->getTokenLength() != 0)) {
    // get token bytes in Network Byte Order
    auto token_bytes = token_->getBytes(false);
    result.insert(result.end(), token_bytes.begin(), token_bytes.end());
  }

  vector<uint8_t> option_pack = encode(options_);
  result.insert(result.end(), option_pack.begin(), option_pack.end());

  if (payload_) {
    // get payload bytes in Network Byte Order
    vector<uint8_t> payload = payload_->getBytes(false);
    if (!options_.empty())
      result.push_back(PAYLOAD_MARKER);
    result.insert(result.end(), payload.begin(), payload.end());
  }

  return result;
}

string Message::toHexString() {
  auto datagram = toPacket();
  return HSCUL::hexify(datagram);
}

size_t Message::hash() const {
  size_t header_hash = header_->hash();
  size_t token_hash = token_->hash();
  size_t token_offset = header_->size();
  size_t port_offset = token_offset + token_->size();
  size_t address_hash = std::hash<string>{}(address_ip_);
  size_t address_offset = sizeof(address_port_) + port_offset;

  return (address_hash << address_offset) | (address_port_ << port_offset) |
         token_hash << token_offset | header_hash;
}

string Message::getAddressIP() const { return address_ip_; }

unsigned int Message::getAddressPort() const { return address_port_; }

HeaderPtr Message::getHeader() const { return header_; }

TokenPtr Message::getToken() const { return token_; }

Options Message::getOptions() const { return options_; }

PayloadPtr Message::getPayload() const { return payload_; }

size_t Message::size() const {
  auto result = header_->size();
  for (auto option : options_) {
    result += option.second->size();
  }

  auto payload = payload_->getBytes();
  if (!payload.empty()) {
    if (!options_.empty()) {
      result += 1; // count payload marker
    }
    result += payload.size();
  }

  return result;
}

bool operator==(const Message &lhs, const Message &rhs) {
  return (lhs.address_ip_ == rhs.address_ip_) &&
         (lhs.address_port_ == rhs.address_port_) &&
         (lhs.header_ == rhs.header_);
}

bool operator<(const Message &lhs, const Message &rhs) {
  return lhs.hash() < rhs.hash();
}

} // namespace CoAP

namespace std {
size_t hash<CoAP::Message>::operator()(const CoAP::Message &value) const {
  size_t ip_hash = hash<string>{}(value.getAddressIP());
  size_t port_hash = hash<unsigned int>{}(value.getAddressPort());
  size_t header_hash = hash<CoAP::Header>{}(*(value.getHeader()));

  size_t port_offset = 4;
  size_t ip_offset = sizeof(unsigned int) + port_offset;

  return (ip_hash << ip_offset) | (port_hash | port_offset) | header_hash;
}
} // namespace std