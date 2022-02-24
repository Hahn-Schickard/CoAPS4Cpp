#ifndef __COAP_OPTION_RESOLVER_HPP
#define __COAP_OPTION_RESOLVER_HPP

#include "Accept.hpp"
#include "ContentFormat.hpp"
#include "ETag.hpp"
#include "IfMatch.hpp"
#include "IfNoneMatch.hpp"
#include "LocationPath.hpp"
#include "LocationQuery.hpp"
#include "MaxAge.hpp"
#include "ProxyScheme.hpp"
#include "ProxyUri.hpp"
#include "Size1.hpp"
#include "UriHost.hpp"
#include "UriPath.hpp"
#include "UriPort.hpp"
#include "UriQuery.hpp"

#include <stdexcept>

namespace CoAP {

/**
 * @brief Returns the actual option type
 *
 * @tparam OptionType
 * @param option
 * @return OptionType
 */
template <typename OptionType> OptionType resolve(OptionPtr option) {
  throw std::logic_error("Could not resolve a given OptionPtr");
}
} // namespace CoAP
#endif //__COAP_OPTION_RESOLVER_HPP