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
  OptionIsNotImplemented(std::string const &option_name)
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
std::vector<uint8_t> encode(Options options);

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
OptionPtr build(OptionNumber option, std::string value);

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
OptionPtr build(OptionNumber option, std::vector<uint8_t> value);

/**
 * @brief Creates an Options based on a given OptionNumber with a a given
 * uint16_t as it's value
 *
 * @throws OptionIsNotImplemented if a given OptionNumber is not implemented
 * @throws std::invalid_argument if a requested Option does not support uint16_t
 * as it's value
 *
 * @param option
 * @param value
 * @return OptionPtr
 */
OptionPtr build(OptionNumber option, uint16_t value);

/**
 * @brief Creates an Options based on a given OptionNumber with a a given
 * uint32_t as it's value
 *
 * @throws OptionIsNotImplemented if a given OptionNumber is not implemented
 * @throws std::invalid_argument if a requested Option does not support uint32_t
 * as it's value
 *
 * @param option
 * @param value
 * @return OptionPtr
 */
OptionPtr build(OptionNumber option, uint32_t value);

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
OptionPtr build(OptionNumber option, OptionPtr value);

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