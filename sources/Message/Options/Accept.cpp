#include "Accept.hpp"
#include "SupportedContentFormats.hpp"

#include "HSCUL/System.hpp"

using namespace std;
using namespace HSCUL;
namespace CoAP {

Accept::Accept() : Accept(ContentFormatEncodings::PlainText::index) {}

Accept::Accept(ContentFormatPtr format_type)
    : Option(OptionNumber::ACCEPT, true, false, false, 2, 2),
      value_(format_type) {}

Accept::Accept(vector<uint8_t> bytes)
    : Option(OptionNumber::ACCEPT, true, false, false, bytes.size(), 2),
      value_(make_shared<ContentFormat>(bytes)) {}

Accept::Accept(size_t content_format_index)
    : Option(OptionNumber::ACCEPT, true, false, false,
             actualSize(content_format_index), 2),
      value_(make_shared<ContentFormat>(content_format_index)) {}

vector<uint8_t> Accept::encode() {
  if (value_->getIndex() != 0) {
    return value_->encode();
  } else {
    // since accept has no default value, we need to set 0 for Plain Text
    return vector<uint8_t>{0};
  }
}

string Accept::getValueAsString() { return value_->getValueAsString(); }

ContentFormatPtr Accept::getValue() { return value_; }

bool operator==(const Accept &lhs, const Accept &rhs) {
  return ((lhs.value_ == rhs.value_) ? true : false);
}
} // namespace CoAP
