#include "Header.hpp"

#include <random>

using namespace std;
namespace CoAP {

static constexpr auto MAX_MESSAGE_ID = 65535;
static constexpr uint8_t MAX_TOKEN_SIZE = 8;

Network_IO_Exception::Network_IO_Exception(const string& message)
    : runtime_error(message) {}

string toString(MessageType type) {
  switch (type) {
  case MessageType::Confirmable: {
    return "Confirmable";
  }
  case MessageType::Non_Confirmable: {
    return "Non Confirmable";
  }
  case MessageType::Acknowledgment: {
    return "Acknowledgment";
  }
  case MessageType::Reset: {
    return "Reset";
  }
  default: {
    return "Malformated Type";
  }
  }
}

string toString(CodeType type) {
  switch (type) {
  case CodeType::Get: {
    return "001 Request: Get";
  }
  case CodeType::Post: {
    return "002 Request: Post";
  }
  case CodeType::Put: {
    return "003 Request: Put";
  }
  case CodeType::Delete: {
    return "004 Request: Delete";
  }
  case CodeType::Fetch: {
    return "005 Request: Fetch";
  }
  case CodeType::iPatch: {
    return "007 Request: iPatch";
  }
  case CodeType::Ok: {
    return "200 Response: Ok";
  }
  case CodeType::Created: {
    return "201 Response: Created";
  }
  case CodeType::Deleted: {
    return "202 Response: Deleted";
  }
  case CodeType::Changed: {
    return "204 Response: Changed";
  }
  case CodeType::Content: {
    return "205 Response: Content";
  }
  case CodeType::Continue: {
    return "231 Response: Continue";
  }
  case CodeType::Bad_Request: {
    return "400 Response: Bad Request";
  }
  case CodeType::Unauthorized: {
    return "401 Response: Unauthorized";
  }
  case CodeType::Forbidden: {
    return "403 Response: Forbidden";
  }
  case CodeType::Not_Found: {
    return "404 Response: Not Found";
  }
  case CodeType::Method_Not_Allowed: {
    return "405 Response: Method Not Allowed";
  }
  case CodeType::Not_Acceptable: {
    return "406 Response: Not Acceptable";
  }
  case CodeType::Request_Entity_Incomplete: {
    return "408 Response: Request Entity Incomplete";
  }
  case CodeType::Precognition_Failed: {
    return "412 Response: Precognition Failed";
  }
  case CodeType::Request_Entity_Too_Large: {
    return "413 Response: Request Entity Too Large";
  }
  case CodeType::Unsupported_Content_Format: {
    return "415 Response: Unsupported Content";
  }
  case CodeType::Internal_Server_Error: {
    return "500 Response: Internal Server Error";
  }
  case CodeType::Not_Implemented: {
    return "501 Response: Not Implemented";
  }
  case CodeType::Bad_Gateway: {
    return "502 Response: Bad Gateway";
  }
  case CodeType::Service_Unavailable: {
    return "503 Response: Service Unavailable";
  }
  case CodeType::Gateway_Timeout: {
    return "504 Response: Gateway Timeout";
  }
  case CodeType::Proxying_Not_Supported: {
    return "505 Response: Proxying Not SUpported";
  }
  case CodeType::CSM: {
    return "701 Signaling Code: CSM";
  }
  case CodeType::Ping: {
    return "702 Signaling Code: Ping";
  }
  case CodeType::Pong: {
    return "703 Signaling Code: Pong";
  }
  case CodeType::Release: {
    return "704 Signaling Code: Release";
  }
  case CodeType::Abort: {
    return "705 Signaling Code: Abort";
  }
  default: {
    return "Unhandled Response";
  }
  }
}

uint16_t generateMessageID() {
  random_device randomization_device;
  mt19937 generator(randomization_device());

  uniform_int_distribution<> random_number_pool(0, MAX_MESSAGE_ID);
  return random_number_pool(generator);
}

Header::Header(MessageType type, uint8_t token_length, CodeType code_type)
    : Header(type, token_length, code_type, generateMessageID()) {}

Header::Header(MessageType type, uint8_t token_length, CodeType code_type,
    uint16_t message_id)
    : type_(type), token_length_(token_length), code_(code_type),
      message_id_(message_id) {
  if (token_length > MAX_TOKEN_SIZE) {
    string error_msg = "Given token length of " + to_string(token_length) +
        " bytes exceeds maximum token size of 8 bytes";
    throw overflow_error(error_msg);
  }
}

// NOLINTBEGIN(readability-magic-numbers)
uint64_t Header::hash() const {
  uint64_t result = 0;
  result |= static_cast<uint64_t>(type_) << 32;
  result |= static_cast<uint64_t>(token_length_) << 24;
  result |= static_cast<uint64_t>(code_) << 16;
  result |= message_id_;

  return result;
}

size_t Header::size() const { return 4; }

bool operator==(const Header& lhs, const Header& rhs) {
  return lhs.hash() == rhs.hash();
}

bool operator<(const Header& lhs, const Header& rhs) {
  return lhs.hash() < rhs.hash();
}

vector<uint8_t> Header::encode() const {
  vector<uint8_t> result(4);
  result[0] = 0x40; // set CoAP version to 1
  result[0] = result[0] | (static_cast<int>(type_) << 4); // set message type;
  result[0] = result[0] | token_length_; // set token length
  result[1] = static_cast<int>(code_);
  result[2] = message_id_ >> 8; // set id MSB
  result[3] = message_id_ & 0xFF; // set id LSB

  return result;
}
// NOLINTEND(readability-magic-numbers)

MessageType Header::getMessageType() const { return type_; }

uint8_t Header::getTokenLength() const { return token_length_; }

CodeType Header::getCodeType() const { return code_; }

uint16_t Header::getMessageID() const { return message_id_; }

} // namespace CoAP

namespace std {
size_t hash<CoAP::Header>::operator()(const CoAP::Header& value) const {
  return value.hash();
}
} // namespace std