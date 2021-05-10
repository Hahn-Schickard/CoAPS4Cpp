#include "Accept.hpp"
#include "../Utilities/PrimitiveConverter.hpp"

using namespace std;
using namespace utility;
namespace CoAP {

Accept::Accept() : Option(OptionNumber::ACCEPT, 2, true, false, false, 2) {}

Accept::Accept(ContentFormatPtr format_type)
    : Option(OptionNumber::ACCEPT, 2, true, false, false, 2),
      value_(format_type) {}

Accept::Accept(vector<uint8_t> bytes)
    : Option(OptionNumber::ACCEPT, bytes.size(), true, false, false, 2) {
  if (!bytes.empty()) {
    uint16_t content_format_index;
    if (bytes.size() > 2) {
      throw invalid_argument(
          "Accept constructor argument can not be larger than 2 bytes!");
    } else if (bytes.size() == 2) {
      content_format_index = bytes[0] << 8 | bytes[1];
    } else {
      content_format_index = bytes[0];
    }
    value_ = make_shared<ContentFormat>(content_format_index);
  } else {
    throw invalid_argument("Accept constructor argument can not be empty");
  }
}

Accept::Accept(uint16_t content_format_index)
    : Option(OptionNumber::ACCEPT, actualSize(content_format_index), true,
             false, false, 2),
      value_(make_shared<ContentFormat>(content_format_index)) {}

vector<uint8_t> Accept::getValue() { return value_->getValue(); }

string Accept::getAsString() { return value_->getAsString(); }

ContentFormatPtr Accept::getAcceptableContentFormat() { return value_; }

bool operator==(const Accept &lhs, const Accept &rhs) {
  return ((lhs.value_ == rhs.value_) ? true : false);
}
} // namespace CoAP
