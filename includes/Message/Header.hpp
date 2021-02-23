#ifndef __COAP_HEADER_DEFINITION_HPP
#define __COAP_HEADER_DEFINITION_HPP

#include <cstdint>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace CoAP {

struct Network_IO_Exception : public std::runtime_error {
  Network_IO_Exception(std::string const &message)
      : std::runtime_error(message) {}
};

enum class MessageType : uint8_t {
  CONFIRMABLE = 0,
  NON_CONFIRMABLE = 1,
  ACKNOWLEDGMENT = 2,
  RESET = 3,
  UNKNOWN
};

std::string toString(MessageType type);

enum class CodeType : uint8_t {
  // Requests
  GET = 0x01,
  POST = 0x02,
  PUT = 0x03,
  DELETE = 0x04,
  FETCH = 0x05,
  iPATCH = 0x07,
  // Responses
  OK = 0x40,
  CREATED = 0x41,
  DELETED = 0x42,
  CHANGED = 0x44,
  CONTENT = 0x45,
  CONTINUE = 0x5F,
  BAD_REQUEST = 0x80,
  UNAUTHORIZED = 0x81,
  FORBIDDEN = 0x83,
  NOT_FOUND = 0x84,
  METHOD_NOT_ALLOWED = 0x85,
  NOT_ACCEPTABLE = 0x86,
  REQUEST_ENTITY_INCOMPLETE = 0x88,
  PRECOGNITION_FAILED = 0x8C,
  REQUEST_ENTITY_TOO_LARGE = 0x8D,
  UNSUPPORTED_CONTENT_FORMAT = 0x8F,
  CSM = 0xE1,
  PING = 0xE2,
  PONG = 0xE3,
  RELEASE = 0xE4,
  ABORT = 0xE5,
  UNHANDLED
};

std::string toString(CodeType type);

class Header {
  MessageType type_ = MessageType::UNKNOWN;
  uint8_t token_length_ = 0;
  CodeType code_ = CodeType::UNHANDLED;
  uint16_t message_id_ = 0;

public:
  Header() = default;
  Header(MessageType type, uint8_t message_length, CodeType code_type);
  Header(MessageType type, uint8_t message_length, CodeType code_type,
         uint16_t message_id);

  friend bool operator==(const Header &lhs, const Header &rhs);
  friend bool operator<(const Header &lhs, const Header &rhs);

  uint64_t hash() const;
  size_t size() const;

  std::vector<uint8_t> toPacket() const;
  MessageType getMesageType() const;
  uint8_t getTokenLenght() const;
  CodeType getCodeType() const;
  uint16_t getMessageID() const;
};

using HeaderPtr = std::shared_ptr<Header>;

/**
 * @brief Creates a shared Header object from a given udp datagram, throws
 * Network_IO_Exception if the given datagram is malformated
 *
 * @param header_datagram
 * @return HeaderPtr
 */
HeaderPtr fromPacket(std::vector<uint8_t> header_datagram);

} // namespace CoAP

namespace std {
template <> struct hash<CoAP::Header> {
  size_t operator()(const CoAP::Header &value) const;
};
} // namespace std

#endif //__COAP_HEADER_DEFINITION_HPP