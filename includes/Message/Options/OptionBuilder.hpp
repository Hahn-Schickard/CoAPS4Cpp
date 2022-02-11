#ifndef __COAP_OPTION_BUILDER_HPP
#define __COAP_OPTION_BUILDER_HPP

#include "Option.hpp"

#include <cstdint>
#include <deque>
#include <exception>
#include <memory>

namespace CoAP {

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

OptionPtr build(OptionNumber option, std::string value);
OptionPtr build(OptionNumber option, uint16_t value);
OptionPtr build(OptionNumber option, uint64_t value);
OptionPtr build(OptionNumber option, OptionPtr value);

Options &operator+=(Options &buffer, const OptionPtr &option);
} // namespace CoAP

#endif //__COAP_OPTION_BUILDER_HPP