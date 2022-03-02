#ifndef __COAP_MESSAGE_DECODER_HPP
#define __COAP_MESSAGE_DECODER_HPP

#include "Message.hpp"

namespace CoAP {
/**
 * @defgroup CoAP_Decoder CoAP Message Decoder
 * Contains stand alone functions that decode a given UDP datagram as a CoAP
 * Message
 * @addtogroup CoAP_Decoder
 * @{
 */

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
HeaderPtr makeHeader(std::vector<uint8_t> &udp_datagram);

/**
 * @brief Extracts the requested size of a CoAP Token from a given UDP datagram.
 * This MUST be called after makeHeader() function but before processOptions(),
 * token_length should be set from previously extraced Header
 *
 * This function is used by the internal Socket implementation
 *
 * @attention The given vector will be modified internally
 *
 * @param udp_datagram
 * @param token_length
 * @return TokenPtr
 */
TokenPtr processToken(std::vector<uint8_t> &udp_datagram, uint8_t token_length);

/**
 * @brief Extracts all of the encoded options within a given UDP datagram.
 * This MUST be called after processToken() function but before processPayload()
 *
 * This function is used by the internal Socket implementation
 *
 * @attention The given vector will be modified internally
 *
 * @param udp_datagram
 * @return Options
 */
Options processOptions(std::vector<uint8_t> &udp_datagram);

/**
 * @brief Extracts the Payload of a given UDP Datagram based on previously
 * extracted Options. If no ContentFormat Option is found, OctetStream is
 * assumed
 *
 * This MUST be called after processOptions(), the remaining udp_datagram will
 * be set as the payload value
 *
 * This function is used by the internal Socket implementation
 *
 * @param udp_datagram
 * @param options
 * @return PayloadPtr
 */
PayloadPtr processPayload(std::vector<uint8_t> &udp_datagram, Options options);
/** @}*/
} // namespace CoAP

#endif //__COAP_MESSAGE_DECODER_HPP