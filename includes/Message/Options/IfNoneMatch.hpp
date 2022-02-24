#ifndef __COAP_OPTION_IF_NONE_MATCH_DEFINITION_HPP
#define __COAP_OPTION_IF_NONE_MATCH_DEFINITION_HPP

#include "Option.hpp"

#include <string>

namespace CoAP {
/**
 * @addtogroup CoAP_Options
 * @{
 */

/**
 * @brief Used to make a conditional request on the nonexistence of the target
 * resource.
 *
 * If the target resource does exist, then the condition is not fulfilled.
 *
 * The If-None-Match Option carries no value.
 *
 * @see IfMatch
 * @see https://datatracker.ietf.org/doc/html/rfc7252/#section-5.10.8
 *
 */
class IfNoneMatch : public Option {
public:
  /**
   * @brief Creates a standard instance
   *
   */
  IfNoneMatch()
      : Option(OptionNumber::IF_NONE_MATCH, true, false, false, 0, 0) {}
};
/** @}*/
} // namespace CoAP
#endif //__COAP_OPTION_IF_NONE_MATCH_DEFINITION_HPP