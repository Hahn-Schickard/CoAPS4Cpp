#ifndef __COAP_OPTION_CONTENT_FORMAT_DEFINITION_HPP
#define __COAP_OPTION_CONTENT_FORMAT_DEFINITION_HPP

#include "Option.hpp"

#include <cstdint>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace CoAP {

struct UnsupportedContentFormat : public std::domain_error {
  UnsupportedContentFormat(uint16_t format_id)
      : std::domain_error("Contet Format with index " +
                          std::to_string(format_id) + " is not supported!") {}
};

extern std::map<uint16_t, std::string> SUPPORTED_CONTENT_FORMAT_TYPES;

class ContentFormat : public Option {
  std::pair<uint16_t, std::string> value_;

public:
  ContentFormat();
  ContentFormat(std::vector<uint8_t> value);
  ContentFormat(uint16_t value);

  std::vector<uint8_t> getValue() override;
  std::string getAsString() override;
  uint16_t getIndex();

  friend bool operator==(const ContentFormat &lhs, const ContentFormat &rhs);
  friend bool operator==(std::shared_ptr<ContentFormat> lhs,
                         std::shared_ptr<ContentFormat> rhs);
};

using ContentFormatPtr = std::shared_ptr<ContentFormat>;
} // namespace CoAP

#endif //__COAP_OPTION_CONTENT_FORMAT_DEFINITION_HPP