#include "Header.hpp"

#include <random>

#define MAX_MESSAGE_ID 65535

using namespace std;
namespace CoAP {

Network_IO_Exception::Network_IO_Exception(string const &message)
    : runtime_error(message) {}

string toString(MessageType type) {
  switch (type) {
  case MessageType::CONFIRMABLE: {
    return "Confirmable";
  }
  case MessageType::NON_CONFIRMABLE: {
    return "Non Confirmable";
  }
  case MessageType::ACKNOWLEDGMENT: {
    return "Acknowledgment";
  }
  case MessageType::RESET: {
    return "Reset";
  }
  default: { return "Malformated Type"; }
  }
}

string toString(CodeType type) {
  switch (type) {
  case CodeType::GET: {
    return "001 Request: Get";
  }
  case CodeType::POST: {
    return "002 Request: Post";
  }
  case CodeType::PUT: {
    return "003 Request: Put";
  }
  case CodeType::DELETE: {
    return "004 Request: Delete";
  }
  case CodeType::FETCH: {
    return "005 Request: Fetch";
  }
  case CodeType::iPATCH: {
    return "007 Request: iPatch";
  }
  case CodeType::OK: {
    return "200 Response: OK";
  }
  case CodeType::CREATED: {
    return "201 Response: Created";
  }
  case CodeType::DELETED: {
    return "202 Response: Deleted";
  }
  case CodeType::CHANGED: {
    return "204 Response: Changed";
  }
  case CodeType::CONTENT: {
    return "205 Response: Content";
  }
  case CodeType::CONTINUE: {
    return "231 Response: Continue";
  }
  case CodeType::BAD_REQUEST: {
    return "400 Response: Bad Request";
  }
  case CodeType::UNAUTHORIZED: {
    return "401 Response: Unauthorized";
  }
  case CodeType::FORBIDDEN: {
    return "403 Response: Forbidden";
  }
  case CodeType::NOT_FOUND: {
    return "404 Response: Not Found";
  }
  case CodeType::METHOD_NOT_ALLOWED: {
    return "405 Response: Method Not Allowed";
  }
  case CodeType::NOT_ACCEPTABLE: {
    return "406 Response: Not Acceptable";
  }
  case CodeType::REQUEST_ENTITY_INCOMPLETE: {
    return "408 Response: Request Entity Incomplete";
  }
  case CodeType::PRECOGNITION_FAILED: {
    return "412 Response: Precognition Failed";
  }
  case CodeType::REQUEST_ENTITY_TOO_LARGE: {
    return "413 Response: Request Entity Too Large";
  }
  case CodeType::UNSUPPORTED_CONTENT_FORMAT: {
    return "415 Response: Unsupported Content";
  }
  case CodeType::CSM: {
    return "701 Signaling Code: CSM";
  }
  case CodeType::PING: {
    return "702 Signaling Code: Ping";
  }
  case CodeType::PONG: {
    return "703 Signaling Code: Pong";
  }
  case CodeType::RELEASE: {
    return "704 Signaling Code: Release";
  }
  case CodeType::ABORT: {
    return "705 Signaling Code: Abort";
  }
  default: { return "Unhandled Response"; }
  }
}

TokenSize toTokenSize(uint8_t token_size) {
  if (token_size > 8) {
    throw logic_error("Tokens longer than a byte are not supported!");
  } else {
    return static_cast<TokenSize>(token_size);
  }
}

uint16_t generateMessageID() {
  random_device randomization_device;
  mt19937 generator(randomization_device());

  uniform_int_distribution<> random_number_pool_(0, MAX_MESSAGE_ID);
  return random_number_pool_(generator);
}

Header::Header(MessageType type, TokenSize token_length, CodeType code_type)
    : Header(type, token_length, code_type, generateMessageID()) {}

Header::Header(MessageType type, TokenSize token_length, CodeType code_type,
               uint16_t message_id)
    : type_(type), token_length_(static_cast<uint8_t>(token_length)),
      code_(code_type), message_id_(message_id) {}

uint64_t Header::hash() const {
  uint64_t result = 0;
  result |= static_cast<uint64_t>(type_) << 32;
  result |= static_cast<uint64_t>(token_length_) << 24;
  result |= static_cast<uint64_t>(code_) << 16;
  result |= message_id_;

  return result;
}

size_t Header::size() const { return 4; }

bool operator==(const Header &lhs, const Header &rhs) {
  return lhs.hash() == rhs.hash();
}

bool operator<(const Header &lhs, const Header &rhs) {
  return lhs.hash() < rhs.hash();
}

vector<uint8_t> Header::toPacket() const {
  vector<uint8_t> result(4);
  result[0] = 0x40; // set CoAP version to 1
  result[0] = result[0] | (static_cast<int>(type_) << 4); // set message type;
  result[0] = result[0] | token_length_;                  // set token length
  result[1] = static_cast<int>(code_);
  result[2] = message_id_ >> 8;   // set id MSB
  result[3] = message_id_ & 0xFF; // set id LSB

  return result;
}

MessageType Header::getMesageType() const { return type_; }

uint8_t Header::getTokenLength() const { return token_length_; }

CodeType Header::getCodeType() const { return code_; }

uint16_t Header::getMessageID() const { return message_id_; }

HeaderPtr fromPacket(vector<uint8_t> header_datagram) {
  HeaderPtr result;
  if (!header_datagram.empty()) {
    int coap_ver = (0xC0 & header_datagram[0]) >> 6;
    if ((coap_ver != 1)) {
      string error_msg = "Malformated header: CoAP version " +
                         to_string(coap_ver) + " is not supported.";
      throw Network_IO_Exception(error_msg);
    } else if (header_datagram.size() != 4) {
      string error_msg =
          "Malformated header: Expected a 4 byte header, received: " +
          to_string(header_datagram.size());
      throw Network_IO_Exception(error_msg);
    }

    auto type = static_cast<MessageType>((0x30 & header_datagram[0]) >> 4);
    auto token_length = 0x0F & header_datagram[0];
    auto code = static_cast<CodeType>(header_datagram[1]);
    auto message_id = (header_datagram[2] << 8) | (header_datagram[3]);

    return make_shared<Header>(type, static_cast<TokenSize>(token_length), code,
                               message_id);
  }
  return move(result);
}

} // namespace CoAP

namespace std {
size_t hash<CoAP::Header>::operator()(const CoAP::Header &value) const {
  return value.hash();
}
} // namespace std