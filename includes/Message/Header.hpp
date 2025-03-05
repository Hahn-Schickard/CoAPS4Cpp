#ifndef __COAP_HEADER_DEFINITION_HPP
#define __COAP_HEADER_DEFINITION_HPP

#include <cstdint>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace CoAP {
/**
 * @addtogroup CoAP_Message
 * @{
 */

struct Network_IO_Exception : public std::runtime_error {
  Network_IO_Exception(std::string const& message);
};

/**
 * @brief Models CoAP Message types as defined by RFC7252 section 4.3 table 1
 *
 * @see https://datatracker.ietf.org/doc/html/rfc7252#section-4
 *
 */
enum class MessageType : uint8_t {
  Confirmable =
      0, /*!< A request, which expects to get a response type of ACK or RST  */
  Non_Confirmable =
      1, /*!< A request, which does not expect to get a response of any kind */
  Acknowledgment = 2, /*!< A response, which specifies that either CON or NCN
                         request was handled  */
  Reset = 3, /*!< A response, which specifies that either CON or NCN request is
                missing some context */
  Unknown /*!< Fallback value, DO NOT USE */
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
  Get = 0x01, /*!< RFC7252 Get class 0.01, see
                 https://datatracker.ietf.org/doc/html/rfc7252#section-5.8.1 */
  Post = 0x02, /*!< RFC7252 Post class 0.02, see
                  https://datatracker.ietf.org/doc/html/rfc7252#section-5.8.2 */
  Put = 0x03, /*!< RFC7252 Put class 0.03, see
                 https://datatracker.ietf.org/doc/html/rfc7252#section-5.8.3 */
  Delete =
      0x04, /*!< RFC7252 Delete class 0.04, see
               https://datatracker.ietf.org/doc/html/rfc7252#section-5.8.4 */
  Fetch = 0x05, /*!< RFC8132 Fetch class 0.05, see
                   https://datatracker.ietf.org/doc/html/rfc8132#section-1.1 */
  iPatch = 0x07, /*!< RFC8132 iPatch class 0.07, see
                    https://datatracker.ietf.org/doc/html/rfc8132#section-1.2 */
  // Responses
  Ok = 0x40, /*!< RFC2616 Ok class 2.00, see
                https://datatracker.ietf.org/doc/html/rfc2616#section-10.2.1 */
  Created =
      0x41, /*!< RFC7252 Created class 2.01, see
               https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.1.1 */
  Deleted =
      0x42, /*!< RFC7252 Deleted class 2.02, see
               https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.1.2 */
  Changed =
      0x44, /*!< RFC7252 Changed class 2.04, see
               https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.1.4 */
  Content =
      0x45, /*!< RFC7252 Content class 2.05, see
               https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.1.5 */
  Continue =
      0x5F, /*!< RFC7959 Continue class 2.31, see
               https://datatracker.ietf.org/doc/html/rfc7959#section-2.9.1 */
  Bad_Request =
      0x80, /*!< RFC7252 BAD REQUEST class 4.00, see
               https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.2.1 */
  Unauthorized =
      0x81, /*!< RFC7252 Unauthorized class 4.01, see
               https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.2.2 */
  Bad_Option =
      0x82, /*!< RFC7252 BAD OPTION class 4.02, see
               https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.2.3 */
  Forbidden =
      0x83, /*!< RFC7252 Forbidden class 4.03, see
               https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.2.4 */
  Not_Found =
      0x84, /*!< RFC7252 NOT FOUND class 4.04, see
               https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.2.5 */
  Method_Not_Allowed =
      0x85, /*!< RFC7252 METHOD NOT ALLOWED class 4.05, see
               https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.2.6 */
  Not_Acceptable =
      0x86, /*!< RFC7252 NOT ACCEPTABLE class 4.06, see
               https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.2.7 */
  Request_Entity_Incomplete =
      0x88, /*!< RFC7959 REQUEST ENTITY INCOMPLETE class 4.08, see
               https://datatracker.ietf.org/doc/html/rfc7959#section-2.9.2 */
  Precognition_Failed =
      0x8C, /*!< RFC7252 PRECONDITION FAILED class 4.12, see
               https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.2.8 */
  Request_Entity_Too_Large =
      0x8D, /*!< RFC7252 REQUEST ENTITY TOO LARGE class 4.13, see
               https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.2.9 */
  Unsupported_Content_Format =
      0x8F, /*!< RFC7252 UNSUPPORTED Content-FORMAT class 4.15, see
               https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.2.10 */
  Internal_Server_Error =
      0xA0, /*!< RFC7252 INTERNAL SERVER ERROR class 5.00, see
https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.3.1 */
  Not_Implemented = 0xA1, /*!< RFC7252 NOT IMPLEMENTED class 5.01, see
https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.3.2 */
  Bad_Gateway = 0xA2, /*!< RFC7252 BAD GATEWAY class 5.02, see
https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.3.3 */
  Service_Unavailable = 0xA3, /*!< RFC7252 SERVICE UNAVAILABLE class 5.03, see
https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.3.4 */
  Gateway_Timeout = 0xA4, /*!< RFC7252 GATEWAY TIMEOUT class 5.04, see
https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.3.5 */
  Proxying_Not_Supported = 0xA5, /*!< RFC7252 PROXYING NOT SUPPORTED class 5.05,
see https://datatracker.ietf.org/doc/html/rfc7252#section-5.9.3.6 */
  CSM = 0xE1, /*!< RFC8323 CSM class 7.01, see
                 https://datatracker.ietf.org/doc/html/rfc8323#section-11.1 */
  Ping = 0xE2, /*!< RFC8323 Ping class 7.02, see
                  https://datatracker.ietf.org/doc/html/rfc8323#section-11.1  */
  Pong = 0xE3, /*!< RFC8323 Pong class 7.03, see
                  https://datatracker.ietf.org/doc/html/rfc8323#section-11.1  */
  Release =
      0xE4, /*!< RFC8323 Release class 7.04, see
               https://datatracker.ietf.org/doc/html/rfc8323#section-11.1  */
  Abort = 0xE5, /*!< RFC8323 Abort class 7.05, see
                   https://datatracker.ietf.org/doc/html/rfc8323#section-11.1 */
  Unhandled /*!< Fallback value, DO NOT USE */
};

/**
 * @brief Converts a given code type to  human readable format
 *
 * @param type
 * @return std::string
 */
std::string toString(CodeType type);

/**
 * @brief Models the first 4 bytes of a standard CoAP datagram as described in
 * RFC7252.
 *
 * @see https://datatracker.ietf.org/doc/html/rfc7252#section-3
 *
 */
class Header {
  MessageType type_ = MessageType::Unknown;
  uint8_t token_length_ = 0;
  CodeType code_ = CodeType::Unhandled;
  uint16_t message_id_ = 0;

public:
  Header() = default;
  Header(MessageType type, uint8_t token_length, CodeType code_type);
  Header(MessageType type, uint8_t token_length, CodeType code_type,
      uint16_t message_id);

  friend bool operator==(const Header& lhs, const Header& rhs);
  friend bool operator<(const Header& lhs, const Header& rhs);

  uint64_t hash() const;
  size_t size() const;

  std::vector<uint8_t> encode() const;

  MessageType getMessageType() const;
  uint8_t getTokenLength() const;
  CodeType getCodeType() const;
  uint16_t getMessageID() const;
};

using HeaderPtr = std::shared_ptr<Header>;
/** @}*/
} // namespace CoAP

namespace std {
/**
 * @ingroup  CoAP_Message
 */
template <> struct hash<CoAP::Header> {
  size_t operator()(const CoAP::Header& value) const;
};
} // namespace std
#endif //__COAP_HEADER_DEFINITION_HPP