#ifndef __COAP_MESSAGE_DECODER_HPP
#define __COAP_MESSAGE_DECODER_HPP

#include "Logger.hpp"
#include "Message.hpp"

namespace CoAP {
/**
 * @brief CoAP Message Decoder
 * Contains decoding methods for UDP Datagrams
 *
 */
struct MessageDecoder {
  MessageDecoder(std::string socket_name);
  ~MessageDecoder();

  /**
   * @brief Extracts the CoAP Header from a given UDP datagram.
   * This MUST be the first function called on a newly received UDP datagram
   *
   * This function is used by the internal Socket implementation
   *
   * @attention The given vector will be modified internally
   *
   * @param udp_datagram
   * @return HeaderPtr
   */
  HeaderPtr decodeHeader(std::vector<uint8_t> &udp_datagram);

  /**
   * @brief Extracts the remaining CoAP Message based on a given CoAP Header.
   * This uses decodeToken(), decodeOptions() and decodePayload() in the
   * correct order
   *
   * This function is used by the internal Socket implementation
   *
   * @attention The given vector will be modified internally
   *
   * @param header
   * @param sender_address
   * @param sender_port
   * @param udp_datagram
   * @return MessagePtr
   */
  MessagePtr decodeMessage(HeaderPtr header, std::string sender_address,
                           size_t sender_port,
                           std::vector<uint8_t> &udp_datagram);

  /**
   * @brief Extracts the requested size of a CoAP Token from a given UDP
   * datagram. This MUST be called after makeHeader() function but before
   * decodeOptions(), token_length should be set from previously extraced
   * Header
   *
   * This function is used by the internal Socket implementation
   *
   * @attention The given vector will be modified internally
   *
   * @param udp_datagram
   * @param token_length
   * @return TokenPtr
   */
  TokenPtr decodeToken(std::vector<uint8_t> &udp_datagram,
                       uint8_t token_length);

  /**
   * @brief Extracts all of the encoded options within a given UDP datagram.
   * This MUST be called after decodeToken() function but before
   * decodePayload()
   *
   * This function is used by the internal Socket implementation
   *
   * @attention The given vector will be modified internally
   *
   * @param udp_datagram
   * @return Options
   */
  Options decodeOptions(std::vector<uint8_t> &udp_datagram);

  /**
   * @brief Extracts the Payload of a given UDP Datagram based on previously
   * extracted Options. If no ContentFormat Option is found, OctetStream is
   * assumed
   *
   * This MUST be called after decodeOptions(), the remaining udp_datagram will
   * be set as the payload value
   *
   * This function is used by the internal Socket implementation
   *
   * @param udp_datagram
   * @param options
   * @return PayloadPtr
   */
  PayloadPtr decodePayload(std::vector<uint8_t> &udp_datagram, Options options);

private:
  std::shared_ptr<HaSLL::Logger> logger_;
};
} // namespace CoAP

#endif //__COAP_MESSAGE_DECODER_HPP