#include "ContentFormatType.hpp"

using namespace std;

namespace CoAP {

ContentFormatType::ContentFormatType()
    : content_format_type_(make_shared<ContentFormat>()) {}

ContentFormatType::ContentFormatType(uint16_t content_format_type_index)
    : content_format_type_(
          make_shared<ContentFormat>(content_format_type_index)) {}

ContentFormatType::ContentFormatType(
    const ContentFormatPtr& content_format_type)
    : content_format_type_(content_format_type) {}

ContentFormatPtr ContentFormatType::getContentFormat() const {
  return content_format_type_;
}

} // namespace CoAP
