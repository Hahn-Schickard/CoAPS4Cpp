#ifndef __COAP_OPTION_BUILDER_HPP
#define __COAP_OPTION_BUILDER_HPP

#include "Option.hpp"

#include <cstdint>
#include <deque>
#include <memory>
#include <stdexcept>

namespace CoAP {
/**
 * @addtogroup CoAP_Options
 * @{
 */
struct OptionIsNotImplemented : public std::domain_error {
  OptionIsNotImplemented(const std::string &option_name)
      : std::domain_error(std::string("Option " + option_name +
                                      " building is not implemented!")) {}
};

/**
 * @brief Encodes a given option as a byte array. Resulting array will be set to
 * Network Byte Order
 *
 * @param options
 * @return std::vector<uint8_t>
 */
std::vector<uint8_t> encode(const Options& options);

/**
 * @brief Creates an Options based on a given OptionNumber with a a given string
 * as it's value
 *
 * @throws OptionIsNotImplemented if a given OptionNumber is not implemented
 * @throws std::invalid_argument if a requested Option does not support
 * std::string as it's value
 *
 * @param option
 * @param value
 * @return OptionPtr
 */
OptionPtr build(OptionNumber option, const std::string& value);

/**
 * @brief Creates an Options based on a given OptionNumber with a a given opaque
 * byte array as it's value
 *
 * @throws OptionIsNotImplemented if a given OptionNumber is not implemented
 * @throws std::invalid_argument if a requested Option does not support opaque
 * as it's value
 *
 * @param option
 * @param value
 * @return OptionPtr
 */
OptionPtr build(OptionNumber option, const std::vector<uint8_t>& value);

/**
 * @brief Creates an Options based on a given OptionNumber with a a given
 * integer as it's value
 *
 * @throws OptionIsNotImplemented if a given OptionNumber is not implemented
 * @throws std::invalid_argument if a requested Option does not support integer
 * as it's value
 * @throws std::overflow_error if a given integer value is too large for the
 * requested option
 *
 * @param option
 * @param value
 * @return OptionPtr
 */
OptionPtr build(OptionNumber option, size_t value);

/**
 * @brief Creates an Options based on a given OptionNumber with a a given
 * OptionPtr as it's value
 *
 * @throws OptionIsNotImplemented if a given OptionNumber is not implemented
 * @throws std::invalid_argument if a requested Option does not support
 * OptionPtr as it's value
 *
 * @param option
 * @param value
 * @return OptionPtr
 */
OptionPtr build(OptionNumber option, const OptionPtr& value);

/**
 * @brief Utility function to expand an existing Options multimap with a given
 * OptionPtr
 *
 * @param buffer
 * @param option
 * @return Options&
 */
Options &operator+=(Options &buffer, const OptionPtr &option);
/** @}*/
} // namespace CoAP
#endif //__COAP_OPTION_BUILDER_HPP