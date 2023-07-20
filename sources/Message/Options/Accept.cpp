#include "Accept.hpp"
#include "SupportedContentFormats.hpp"

#include "HSCUL/System.hpp"

using namespace std;
using namespace HSCUL;
namespace CoAP {

Accept::Accept() : Accept(ContentFormatEncodings::PlainText::index) {}

Accept::Accept(const ContentFormatPtr& format_type)
    : Option(OptionNumber::ACCEPT, true, false, false, 2, 2),
      value_(format_type) {}

Accept::Accept(const vector<uint8_t>& bytes)
    : Option(OptionNumber::ACCEPT, true, false, false, bytes.size(), 2),
      value_(make_shared<ContentFormat>(bytes)) {}

Accept::Accept(size_t content_format_index)
    : Option(OptionNumber::ACCEPT, true, false, false,
             actualSize(content_format_index), 2),
      value_(make_shared<ContentFormat>(content_format_index)) {}

vector<uint8_t> Accept::encode() const {
  if (value_->getIndex() != 0) {
    return value_->encode();
  } else {
    // since accept has no default value, we need to set 0 for Plain Text
    return vector<uint8_t>{0};
  }
}

string Accept::getValueAsString() const { return value_->getValueAsString(); }

ContentFormatPtr Accept::getValue() const { return value_; }

bool operator==(const Accept &lhs, const Accept &rhs) {
  return lhs.value_ == rhs.value_;
}
} // namespace CoAP
