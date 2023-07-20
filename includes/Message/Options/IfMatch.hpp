#ifndef __COAP_OPTION_IF_MATCH_DEFINITION_HPP
#define __COAP_OPTION_IF_MATCH_DEFINITION_HPP

#include "Option.hpp"

namespace CoAP {
/**
 * @addtogroup CoAP_Options
 * @{
 */

/**
 * @brief Used to make a conditional request on the current existence or value
 * of an ETag for one or more representations of the target resource.
 *
 * The value of an If-Match option is either an ETag or the empty string. An
 * If-Match option with an empty value matches any existing representation
 * (i.e., it places the precondition on the existence of any current
 * representation for the target resource).
 *
 * The If-Match Option can occur multiple times.  If any of the options match,
 * then the condition is fulfilled. If there is one or more If-Match Options,
 * but none of the options match, then the condition is not fulfilled.
 *
 * @see ETag
 * @see https://datatracker.ietf.org/doc/html/rfc7252/#section-5.10.8
 *
 */
class IfMatch : public Option {
  std::vector<uint8_t> value_;

public:
  /**
   * @brief Creates an empty instance
   *
   */
  IfMatch();

  /**
   * @brief Sets a given value as opaque data format
   *
   * @attention given byte array is assumed to be in Network Byte Order (Most
   * Significant Byte first)
   *
   * @throws std::overflow_error if value size exceeds 8 bytes
   *
   * @param value
   */
  IfMatch(const std::vector<uint8_t>& value);

  std::vector<uint8_t> encode() const final;
  std::string getValueAsString() const final;

  std::vector<uint8_t> getValue() const;
};
/** @}*/
} // namespace CoAP
#endif //__COAP_OPTION_IF_MATCH_DEFINITION_HPP