#ifndef __COAP_OPTION_BUILDER_HPP
#define __COAP_OPTION_BUILDER_HPP

#include "Option.hpp"

#include <cstdint>
#include <deque>
#include <stdexcept>
#include <memory>

namespace CoAP {
struct PayloadMarkerDetected : public std::exception {
  const char *what() const throw() { return "Payload Marker Detected"; }
};

struct OptionIsNotImplemented : public std::domain_error {
  OptionIsNotImplemented(std::string const &option_name)
      : std::domain_error(std::string("Option " + option_name +
                                      " building is not implemented!")) {}
};

std::vector<uint8_t> encode(Options options);

OptionPtr build(OptionNumber option, std::string value);
OptionPtr build(OptionNumber option, uint16_t value);
OptionPtr build(OptionNumber option, uint64_t value);
OptionPtr build(OptionNumber option, OptionPtr value);

OptionPtr build(OptionPtr previous, std::deque<uint8_t> &options);

Options &operator+=(Options &buffer, const OptionPtr &option);
} // namespace CoAP

#endif //__COAP_OPTION_BUILDER_HPP