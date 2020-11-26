#include "ContentFormat.hpp"
#include "../Utilities/PrimitiveConverter.hpp"

#include <limits>
#include <stdexcept>

using namespace std;
using namespace utility;
namespace CoAP {

map<uint16_t, string> SUPPORTED_CONTENT_FORMAT_TYPES = {
    {0, "Plain Text"},    {40, "CoRE Link"}, {41, "XML"},
    {42, "Octet Stream"}, {47, "EXI"},       {50, "JSON"}};

pair<uint16_t, string> getContentFormatType(uint16_t contet_format_index) {
  auto contet_format_type =
      SUPPORTED_CONTENT_FORMAT_TYPES.find(contet_format_index);
  if (contet_format_type != SUPPORTED_CONTENT_FORMAT_TYPES.end()) {
    return make_pair(contet_format_type->first, contet_format_type->second);
  } else {
    throw UnsupportedContentFormat(contet_format_index);
  }
}

ContentFormat::ContentFormat()
    : Option(OptionNumber::CONTENT_FORMAT, 2, false, false, false, 2),
      value_(make_pair(numeric_limits<uint16_t>::max(), "Invalid")) {}

ContentFormat::ContentFormat(vector<uint8_t> value)
    : Option(OptionNumber::CONTENT_FORMAT, value.size(), false, false, false,
             2) {
  if (!value.empty()) {
    uint16_t value_key;
    if (value.size() > 2) {
      throw invalid_argument(
          "ContentFormat cosntructor argument can not be larger than 2 bytes!");
    } else if (value.size() == 2) {
      value_key = value[0] << 8 | value[1];
    } else {
      value_key = value[0];
    }
    value_ = getContentFormatType(value_key);
  } else {
    throw invalid_argument(
        "ContentFormat cosntructor argument can not be empty");
  }
}

ContentFormat::ContentFormat(uint16_t value)
    : Option(OptionNumber::CONTENT_FORMAT, 2, false, false, false, 2),
      value_(getContentFormatType(value)) {}

vector<uint8_t> ContentFormat::getValue() { return toBytes(value_.first); }

string ContentFormat::getAsString() { return value_.second; }

uint16_t ContentFormat::getIndex() { return value_.first; }

bool operator==(const ContentFormat &lhs, const ContentFormat &rhs) {
  return ((lhs.value_.first == rhs.value_.first) ? true : false);
}

bool operator==(ContentFormatPtr lhs, ContentFormatPtr rhs) {
  return ((lhs->value_.first == rhs->value_.first) ? true : false);
}

} // namespace CoAP