#ifndef __COAP_OPTION_IF_NONE_MATCH_DEFINITION_HPP
#define __COAP_OPTION_IF_NONE_MATCH_DEFINITION_HPP

#include "Option.hpp"

#include <string>

namespace CoAP {
class IfNoneMatch : public Option {
public:
  IfNoneMatch()
      : Option(OptionNumber::IF_NONE_MATCH, true, false, false, 0, 0) {}
};

} // namespace CoAP

#endif //__COAP_OPTION_IF_NONE_MATCH_DEFINITION_HPP