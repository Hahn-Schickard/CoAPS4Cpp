#include "Message.hpp"
#include "Option_Builder.hpp"
#include "Utilities/Hashers.hpp"

#include <deque>
#include <random>

#define HEADER_SIZE 4
#define PAYLOAD_MARKER 0xFF
#define PAYLOAD_MARKER_SIZE 1
#define MAX_BYTE_VALUE 255
#define MAX_TOKEN_SIZE 8

using namespace std;
namespace CoAP {

vector<uint8_t> generateToken() {
  random_device randomization_device;
  mt19937 generator(randomization_device());

  uniform_int_distribution<> token_part_value(0, MAX_BYTE_VALUE);
  vector<uint8_t> token(MAX_TOKEN_SIZE);
  for (int i = 0; i < MAX_TOKEN_SIZE; i++) {
    token[i] = token_part_value(generator);
  }
  return token;
}

vector<uint8_t> removeSubvector(vector<uint8_t> &parent, size_t end_index,
                                size_t start_index = 0) {
  vector<uint8_t> result;
  if (!parent.empty()) {
    result = vector<uint8_t>(parent.begin() + start_index,
                             parent.begin() + end_index);
    parent.erase(parent.begin() + start_index, parent.begin() + end_index);
  }
  return result;
}

vector<uint8_t> processToken(vector<uint8_t> &udp_datagram,
                             uint8_t token_lenght) {
  if (!udp_datagram.empty()) {
    if (token_lenght > 0) {
      return removeSubvector(udp_datagram, token_lenght);
    }
  }
}

Options processOptions(vector<uint8_t> &udp_datagram) {
  Options options;
  if (!udp_datagram.empty()) {
    deque<uint8_t> payload(udp_datagram.begin(), udp_datagram.end());

    auto previous = OptionPtr();
    OptionPtr current;
    do {
      try {
        current = build(previous, payload);
        options.push_back(current);
        previous = current;
      } catch (PayloadMarkerDetected &exp) {
        payload.erase(payload.begin(), payload.begin() + PAYLOAD_MARKER_SIZE);
        break;
      }
    } while (!payload.empty());
    udp_datagram = vector<uint8_t>(payload.begin(), payload.end());
  }
  return options;
}

PayloadPtr processPayload(vector<uint8_t> &udp_datagram, Options options) {
  if (!udp_datagram.empty()) {
    shared_ptr<ContentFormat> content_format;
    for (auto &option : options) {
      if (option->getOptionNumber() == OptionNumber::CONTENT_FORMAT) {
        content_format = static_pointer_cast<ContentFormat>(option);
        return make_shared<Payload>(content_format->getIndex(), udp_datagram);
      }
    }
  } else {
    return PayloadPtr();
  }
}

Message::Message() : Message(string(), 0, vector<uint8_t>()) {}

Message::Message(string address_ip, unsigned int address_port,
                 vector<uint8_t> udp_datagram)
    : address_ip_(address_ip), address_port_(address_port) {
  vector<uint8_t> bytestream = move(udp_datagram);
  header_ = Header(removeSubvector(bytestream, HEADER_SIZE));
  token_ = processToken(bytestream, header_.getTokenLenght());
  options_ = processOptions(bytestream);
  payload_ = processPayload(bytestream, options_);
}

Message::Message(string address_ip, unsigned int address_port,
                 Header header_data)
    : Message(address_ip, address_port, header_data, generateToken(), Options(),
              PayloadPtr()) {}

Message::Message(string address_ip, unsigned int address_port,
                 Header header_data, vector<uint8_t> token)
    : Message(address_ip, address_port, header_data, token, Options(),
              PayloadPtr()) {}

Message::Message(string address_ip, unsigned int address_port,
                 Header header_data, Options options, PayloadPtr payload)
    : Message(address_ip, address_port, header_data, generateToken(), options,
              payload) {}

Message::Message(string address_ip, unsigned int address_port,
                 Header header_data, vector<uint8_t> token, Options options,
                 PayloadPtr payload)
    : address_ip_(address_ip), address_port_(address_port),
      header_(move(header_data)), token_(move(token)), options_(move(options)),
      payload_(move(payload)) {}

bool operator==(const Message &lhs, const Message &rhs) {
  return (lhs.address_ip_ == rhs.address_ip_) &&
         (lhs.address_port_ == rhs.address_port_) &&
         (lhs.toPacket() == rhs.toPacket());
}

bool operator<(const Message &lhs, const Message &rhs) {
  auto lhs_packet = lhs.toPacket();
  auto lhs_value = lhs.address_ip_ + to_string(lhs.address_port_) +
                   string(lhs_packet.begin(), lhs_packet.end());

  auto rhs_packet = rhs.toPacket();
  auto rhs_value = rhs.address_ip_ + to_string(rhs.address_port_) +
                   string(rhs_packet.begin(), rhs_packet.end());

  return lhs < rhs;
}

vector<uint8_t> Message::toPacket() const {
  auto result = header_.toPacket();

  result.insert(result.end(), token_.begin(), token_.end());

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

string Message::getAddressIP() const { return address_ip_; }

unsigned int Message::getAddressPort() const { return address_port_; }

const Header Message::getHeader() const {
  auto header_copy(header_);
  return header_copy;
}

vector<uint8_t> Message::getToken() const { return token_; }

Options Message::getOptions() const { return options_; }

PayloadPtr Message::getPayload() const { return payload_; }

} // namespace CoAP

namespace std {
size_t hash<CoAP::Message>::operator()(const CoAP::Message &value) const {
  size_t ip_hash = hash<string>{}(value.getAddressIP());
  size_t port_hash = hash<unsigned int>{}(value.getAddressPort());
  size_t header_hash = hash<CoAP::Header>{}(value.getHeader());
  size_t token_hash = hash<vector<uint8_t>>{}(value.getToken());
  auto options = value.getOptions();
  size_t options_hash = 0;
  for (size_t i = 0; i < options.size(); i++) {
    options_hash |= hash<CoAP::Option>{}(*options[i])
                    << (i * options[i]->size());
  }
  auto payload = value.getPayload();
  size_t payload_hash = 0;
  size_t payload_size = 0;
  if (payload) {
    payload_hash = hash<vector<uint8_t>>{}(payload->getBytes());
    payload_size = payload->getBytes().size();
  }

  size_t options_offset = payload_size;
  size_t token_offset = options.size() + options_offset;
  size_t header_offset = value.getToken().size() + token_offset;
  size_t port_offset = 4 + header_offset;
  size_t ip_offset = sizeof(unsigned int) + port_offset;

  return (ip_hash << ip_offset) | (port_hash | port_offset) |
         (header_hash << header_offset) | (token_hash << token_offset) |
         (options_hash << options_offset) | payload_hash;
}
} // namespace std