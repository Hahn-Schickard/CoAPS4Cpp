#include "Message.hpp"
#include "OptionBuilder.hpp"
#include "Utilities/Hashers.hpp"
#include "Utilities/PrimitiveConverter.hpp"

#include <deque>
#include <random>

#define PAYLOAD_MARKER 0xFF
#define MAX_BYTE_VALUE 255
#define MAX_TOKEN_SIZE 8

using namespace std;
namespace CoAP {

vector<uint8_t> generateRandomToken(uint8_t token_size) {
  random_device randomization_device;
  mt19937 generator(randomization_device());

  uniform_int_distribution<> token_part_value(0, MAX_BYTE_VALUE);
  vector<uint8_t> token(token_size);
  for (int i = 0; i < token_size; i++) {
    token[i] = token_part_value(generator);
  }
  return token;
}

Message::Message(string address_ip, unsigned int address_port, HeaderPtr header)
    : address_ip_(address_ip), address_port_(address_port),
      header_(move(header)) {}

Message &Message::operator+=(std::vector<uint8_t> token) {
  if (token_.empty()) {
    token_ = token;
  }
  return *this;
}

Message &Message::operator+=(Options options) {
  if (options_.empty()) {
    options_ = options;
  }
  return *this;
}

Message &Message::operator+=(PayloadPtr payload) {
  if (!payload_) {
    payload_ = payload;
  }
  return *this;
}

bool operator==(const Message &lhs, const Message &rhs) {
  return (lhs.address_ip_ == rhs.address_ip_) &&
         (lhs.address_port_ == rhs.address_port_) &&
         (lhs.header_ == rhs.header_);
}

size_t Message::hash() const {
  size_t header_hash = header_->hash();
  size_t token_hash = getTokenHash();
  size_t token_offset = header_->size();
  size_t port_offset = token_offset + token_.size();
  size_t address_hash = std::hash<string>{}(address_ip_);
  size_t address_offset = sizeof(address_port_) + port_offset;

  return (address_hash << address_offset) | (address_port_ << port_offset) |
         token_hash << token_offset | header_hash;
}

size_t Message::getTokenHash() const {
  return std::hash<vector<uint8_t>>{}(token_);
}

bool operator<(const Message &lhs, const Message &rhs) {
  return lhs.hash() < rhs.hash();
}

size_t Message::size() {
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

void Message::generateToken(TokenSize token_size) {
  token_ = generateRandomToken(static_cast<uint8_t>(token_size));
}

vector<uint8_t> Message::toPacket() {
  auto result = header_->toPacket();

  if ((header_->getTokenLength() != 0)) {
    if (token_.empty()) {
      generateToken(toTokenSize(header_->getTokenLength()));
    }
    result.insert(result.end(), token_.begin(), token_.end());
  }

  vector<uint8_t> option_pack = encode(options_);
  result.insert(result.end(), option_pack.begin(), option_pack.end());

  if (payload_) {
    vector<uint8_t> payload = payload_->getBytes();
    if (!options_.empty())
      result.push_back(PAYLOAD_MARKER);
    result.insert(result.end(), payload.begin(), payload.end());
  }

  return result;
}

string Message::toHexString() {
  auto datagram = toPacket();
  return utility::hexify(datagram);
}

string Message::getAddressIP() const { return address_ip_; }

unsigned int Message::getAddressPort() const { return address_port_; }

HeaderPtr Message::getHeader() const { return header_; }

vector<uint8_t> Message::getToken() const { return token_; }

string Message::getTokenAsHexString() const { return utility::hexify(token_); }

TokenSize Message::getTokensize() const {
  return static_cast<TokenSize>(token_.size());
}

Options Message::getOptions() const { return options_; }

PayloadPtr Message::getPayload() const { return payload_; }

string hexify(vector<uint8_t> data) { return utility::hexify(data); }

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