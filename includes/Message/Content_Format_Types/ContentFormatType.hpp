#ifndef __COAP_CONTENT_FORMAT_TYPE_HPP
#define __COAP_CONTENT_FORMAT_TYPE_HPP

#include "ContentFormat.hpp"
#include "Payload.hpp"

#include <algorithm>
#include <cstdint>
#include <cxxabi.h>
#include <memory>
#include <stdexcept>
#include <string>
#include <typeinfo>
#include <vector>

namespace CoAP {
/**
 * @defgroup CoAP_Content_Format Content Format Definitions
 * Contains all of the natively supported Payload Content Format types
 * definitions as well as their encoders and decoders
 * @addtogroup CoAP_Content_Format
 * @{
 */
struct WrongContentFormatTypeDecoder : public std::domain_error {
  WrongContentFormatTypeDecoder(const std::string &expected_format_type,
                                const ContentFormatPtr& actual_format_type)
      : std::domain_error("Expected " + expected_format_type +
                          " as content format, but payload is in " +
                          actual_format_type->getName() + " content format"),
        format_type_(actual_format_type) {}

  ContentFormatPtr format_type_;
};

struct UnsupportedContentFormatTypeDecoder : public std::runtime_error {
  UnsupportedContentFormatTypeDecoder(
      const std::string &content_format_typename)
      : std::runtime_error("Decoder for " + content_format_typename +
                           " is not implemented!") {}
};
struct UnsupportedContentFormatTypeEncoder : public std::runtime_error {
  UnsupportedContentFormatTypeEncoder(
      const std::string &content_format_typename)
      : std::runtime_error("Encoder for " + content_format_typename +
                           " is not implemented!") {}
};

class ContentFormatType {
  ContentFormatPtr content_format_type_;

public:
  ContentFormatType();
  ContentFormatType(uint16_t content_format_type_index);
  ContentFormatType(const ContentFormatPtr& content_format_type);

  ContentFormatPtr getContentFormat() const;
};

using ContentFormatTypePtr = std::shared_ptr<ContentFormatType>;

/**
 * @brief returns a demangled string from a given typename
 *
 * @param T type - templated type
 *
 * @acknowledgment
 * Kudos to Bunkar & M. Dudley from stackoverflow community for this
 * implementation
 * @link
 * https://stackoverflow.com/questions/1055452/c-get-name-of-type-in-template
 */

template <typename T> static std::string getTypeName(T type) {
  int status;
  std::string type_name = typeid(type).name();
  char *demangled_name =
      abi::__cxa_demangle(type_name.c_str(), NULL, NULL, &status);
  if (status == 0) {
    type_name = demangled_name;
    type_name.erase(std::remove(type_name.begin(), type_name.end(), '*'),
                    type_name.end());
    std::free(demangled_name);
  }
  return type_name;
}

template <typename Format> Format decode(const PayloadPtr& payload) {
  throw UnsupportedContentFormatTypeDecoder(getTypeName(Format()));
}

template <typename Format> PayloadPtr encode(const Format& content) {
  throw UnsupportedContentFormatTypeEncoder(getTypeName(Format()));
}
/** @}*/
} // namespace CoAP
#endif //__COAP_CONTENT_FORMAT_TYPE_HPP