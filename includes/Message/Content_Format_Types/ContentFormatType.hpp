#ifndef __COAP_CONTENT_FORMAT_TYPE_HPP
#define __COAP_CONTENT_FORMAT_TYPE_HPP

#include "ContentFormat.hpp"

#include <cstdint>
#include <memory>
#include <stdexcept>

namespace CoAP {
struct WrongContentFormatTypeDecoder : public std::domain_error {
  WrongContentFormatTypeDecoder(const std::string &expected_format_type,
                                ContentFormatPtr actual_format_type)
      : std::domain_error("Expected " + expected_format_type +
                          " as content format, but payload is in " +
                          actual_format_type->getAsString() +
                          " content format") {}
};

class ContentFormatType {
  ContentFormatPtr content_format_type_;

public:
  ContentFormatType();
  ContentFormatType(uint16_t content_format_type_index);
  ContentFormatType(ContentFormatPtr content_format_type);

  ContentFormatPtr getContentFormat();
};

using ContentFormatTypePtr = std::shared_ptr<ContentFormatType>;
} // namespace CoAP

#endif //__COAP_CONTENT_FORMAT_TYPE_HPP