#ifndef __COAP_HEADER_DEFINITION_HPP
#define __COAP_HEADER_DEFINITION_HPP

#include <cstdint>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace CoAP {

struct Network_IO_Exception : public std::runtime_error {
  Network_IO_Exception(std::string const &message);
};

/**
 * @brief Models CoAP Message types as defined by RFC7252 section 4.3 table 1
 *
 * @see https://datatracker.ietf.org/doc/html/rfc7252#section-4
 *
 */
enum class MessageType : uint8_t {
  CONFIRMABLE =
      0, /*!< A request, which expects to get a response type of ACK or RST  */
  NON_CONFIRMABLE =
      1, /*!< A request, which does not expect to get a response of any kind */
  ACKNOWLEDGMENT = 2, /*!< A response, which specifies that either CON or NCN
                         request was handled  */
  RESET = 3, /*!< A response, which specifies that either CON or NCN request is
                missing some context */
  UNKNOWN    /*!< Fallback value, DO NOT USE */
};

std::string toString(MessageType type);

/**
 * @brief Models CoAP Request/Response identifiers as defined by RFC7252
 *
 * @see https://datatracker.ietf.org/doc/html/rfc7252#section-5
 *
 */
enum class CodeType : uint8_t {
  // Requests
  GET = 0x01,  /*!< RFC7252 GET class 0.01, see
                  https://datatracker.ietf.org/doc/html/rfc7252#section-5.8.1 */
  POST = 0x02, /*!< RFC7252 POST class 0.02, see
                  https://datatracker.ietf.org/doc/html/rfc7252#section-5.8.2 */
  PUT = 0x03,  /*!< RFC7252 PUT class 0.03, see
                  https://datatracker.ietf.org/doc/html/rfc7252#section-5.8.3 */
  DELETE =
      0x04,      /*!< RFC7252 DELETE class 0.04, see
                    https://datatracker.ietf.org/doc/html/rfc7252#section-5.8.4 */
  FETCH = 0x05,  /*!< RFC8132 FETCH class 0.05, see
                    https://datatracker.ietf.org/doc/html/rfc8132#section-1.1 */
  iPATCH = 0x07, /*!< RFC8132 iPATCH class 0.07, see
                    https://datatracker.ietf.org/doc/html/rfc8132#section-1.2 */
  // Responses
  OK = 0x40, /*!< RFC2616 OK class 2.00, see
                https://datatracker.ietf.org/doc/html/rfc2616#section-10.2.1 */
  CREATED =
      0x41, /*!< RFC7252 CREATED class 2.01, see
               https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.1.1 */
  DELETED =
      0x42, /*!< RFC7252 DELETED class 2.02, see
               https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.1.2 */
  CHANGED =
      0x44, /*!< RFC7252 CHANGED class 2.04, see
               https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.1.4 */
  CONTENT =
      0x45, /*!< RFC7252 CONTENT class 2.05, see
               https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.1.5 */
  CONTINUE =
      0x5F, /*!< RFC7959 CONTINUE class 2.31, see
               https://datatracker.ietf.org/doc/html/rfc7959#section-2.9.1 */
  BAD_REQUEST =
      0x80, /*!< RFC7252 BAD REQUEST class 4.00, see
               https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.2.1 */
  UNAUTHORIZED =
      0x81, /*!< RFC7252 UNAUTHORIZED class 4.01, see
               https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.2.2 */
  BAD_OPTION =
      0x82, /*!< RFC7252 BAD OPTION class 4.02, see
               https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.2.3 */
  FORBIDDEN =
      0x83, /*!< RFC7252 FORBIDDEN class 4.03, see
               https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.2.4 */
  NOT_FOUND =
      0x84, /*!< RFC7252 NOT FOUND class 4.04, see
               https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.2.5 */
  METHOD_NOT_ALLOWED =
      0x85, /*!< RFC7252 METHOD NOT ALLOWED class 4.05, see
               https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.2.6 */
  NOT_ACCEPTABLE =
      0x86, /*!< RFC7252 NOT ACCEPTABLE class 4.06, see
               https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.2.7 */
  REQUEST_ENTITY_INCOMPLETE =
      0x88, /*!< RFC7959 REQUEST ENTITY INCOMPLETE class 4.08, see
               https://datatracker.ietf.org/doc/html/rfc7959#section-2.9.2 */
  PRECOGNITION_FAILED =
      0x8C, /*!< RFC7252 PRECONDITION FAILED class 4.12, see
               https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.2.8 */
  REQUEST_ENTITY_TOO_LARGE =
      0x8D, /*!< RFC7252 REQUEST ENTITY TOO LARGE class 4.13, see
               https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.2.9 */
  UNSUPPORTED_CONTENT_FORMAT =
      0x8F,    /*!< RFC7252 UNSUPPORTED CONTENT-FORMAT class 4.15, see
                  https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.2.10 */
  CSM = 0xE1,  /*!< RFC8323 CSM class 7.01, see
                  https://datatracker.ietf.org/doc/html/rfc8323#section-11.1 */
  PING = 0xE2, /*!< RFC8323 PING class 7.02, see
                  https://datatracker.ietf.org/doc/html/rfc8323#section-11.1  */
  PONG = 0xE3, /*!< RFC8323 PONG class 7.03, see
                  https://datatracker.ietf.org/doc/html/rfc8323#section-11.1  */
  RELEASE =
      0xE4, /*!< RFC8323 RELEASE class 7.04, see
               https://datatracker.ietf.org/doc/html/rfc8323#section-11.1  */
  ABORT =
      0xE5, /*!< RFC8323 ABORT class 7.05, see
               https://datatracker.ietf.org/doc/html/rfc8323#section-11.1  */
  UNHANDLED /*!< Fallback value, DO NOT USE */
};

/**
 * @brief Converts a given code type to  human readable format
 *
 * @param type
 * @return std::string
 */
std::string toString(CodeType type);

/**
 * @brief Specifies all viable Token Sizes in bytes
 *
 */
enum class TokenSize : uint8_t { _0 = 0, _1, _2, _3, _4, _5, _6, _7, _8 = 8 };

TokenSize toTokenSize(uint8_t token_size);

/**
 * @brief Models the first 4 bytes of a standard CoAP datagram as described in
 * RFC7252.
 *
 * @see https://datatracker.ietf.org/doc/html/rfc7252#section-3
 *
 */
class Header {
  MessageType type_ = MessageType::UNKNOWN;
  uint8_t token_length_ = 0;
  CodeType code_ = CodeType::UNHANDLED;
  uint16_t message_id_ = 0;

public:
  Header() = default;
  Header(MessageType type, TokenSize token_length, CodeType code_type);
  Header(MessageType type, TokenSize token_length, CodeType code_type,
         uint16_t message_id);

  friend bool operator==(const Header &lhs, const Header &rhs);
  friend bool operator<(const Header &lhs, const Header &rhs);

  uint64_t hash() const;
  size_t size() const;

  std::vector<uint8_t> toPacket() const;
  MessageType getMesageType() const;
  uint8_t getTokenLength() const;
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