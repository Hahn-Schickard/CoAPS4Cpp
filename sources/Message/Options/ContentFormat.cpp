#include "ContentFormat.hpp"
#include "SupportedContentFormats.hpp"

#include "HSCUL/ByteArray.hpp"

#include <limits>
#include <stdexcept>

using namespace std;
using namespace HSCUL;
namespace CoAP {

pair<uint16_t, string> getContentFormatType(uint16_t contet_format_index) {
  auto contet_format_type =
      SupportedContentFormats::getSupportedContentFormat(contet_format_index);
  if (get<0>(contet_format_type) == true) {
    return make_pair(get<1>(contet_format_type), get<2>(contet_format_type));
  } else {
    throw UnsupportedContentFormat(contet_format_index);
  }
}

ContentFormat::ContentFormat()
    : Option(OptionNumber::CONTENT_FORMAT, false, false, false, 2, 2) {
  auto default_index = ContentFormatEncodings::PlainText::index;
  auto default_name = ContentFormatEncodings::PlainText::toString();
  value_ = make_pair(default_index, default_name);
}

ContentFormat::ContentFormat(vector<uint8_t> value)
    : Option(OptionNumber::CONTENT_FORMAT, false, false, false, value.size(),
             2) {
  if (!value.empty()) {
    uint16_t value_key;
    if (value.size() == 2) {
      value_key = value[0] << 8 | value[1];
    } else {
      value_key = value[0];
    }
    value_ = getContentFormatType(value_key);
  } else {
    option_size_ = 2;
    auto default_index = ContentFormatEncodings::PlainText::index;
    auto default_name = ContentFormatEncodings::PlainText::toString();
    value_ = make_pair(default_index, default_name);
  }
}

ContentFormat::ContentFormat(size_t value)
    : Option(OptionNumber::CONTENT_FORMAT, false, false, false,
             actualSize(value), 2),
      value_(getContentFormatType(value)) {
  if (value == 0) {
    // plain text defaults to 0
    option_size_ = 0;
  }
}

vector<uint8_t> ContentFormat::encode() {
  if (value_.first != ContentFormatEncodings::PlainText::index) {
    auto result = HSCUL::toBytes(value_.first, ByteOrder::NetworkByteOrder);
    return result;
  } else {
    // no need to encode plain text since it is default and set to 0
    return vector<uint8_t>();
  }
}

string ContentFormat::getValueAsString() {
  return "Content Format ID " + to_string(value_.first) + " " + value_.second;
}

string ContentFormat::getName() { return value_.second; }

uint16_t ContentFormat::getIndex() { return value_.first; }

bool operator==(const ContentFormat &lhs, const ContentFormat &rhs) {
  return ((lhs.value_.first == rhs.value_.first) ? true : false);
}

bool operator==(ContentFormatPtr lhs, ContentFormatPtr rhs) {
  return ((lhs->value_.first == rhs->value_.first) ? true : false);
}

} // namespace CoAP