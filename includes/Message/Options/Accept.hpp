#ifndef __COAP_OPTION_ACCEPT_DEFINITION_HPP
#define __COAP_OPTION_ACCEPT_DEFINITION_HPP

#include "CoAP_Option.hpp"
#include "ContentFormat.hpp"

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace CoAP {
using ContentFormatPtr = std::shared_ptr<ContentFormat>;
class Accept : public Option {
  ContentFormatPtr value_;

public:
  Accept();
  Accept(ContentFormatPtr format_type);
  Accept(uint16_t content_format_index);
  Accept(std::vector<uint8_t> bytes);

  std::vector<uint8_t> getValue() override;
  std::string getAsString() override;
  ContentFormatPtr getAcceptableContentFormatType();
};
} // namespace CoAP

#endif //__COAP_OPTION_ACCEPT_DEFINITION_HPP