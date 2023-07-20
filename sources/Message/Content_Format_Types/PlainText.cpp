#include "PlainText.hpp"

using namespace std;

namespace CoAP {
PlainText::PlainText() : PlainText(string()) {}

PlainText::PlainText(const vector<uint8_t>& bytestream)
    : ContentFormatType(0), text_(bytestream.begin(), bytestream.end()) {}

PlainText::PlainText(const string& utf_8_string)
    : ContentFormatType(0), text_(utf_8_string) {}

string PlainText::toString() const { return text_; }

template <> PlainText decode(const PayloadPtr& payload) {
  if (payload->getContentFormat()->getIndex() != 0) {
    throw WrongContentFormatTypeDecoder("Plain Text",
                                        payload->getContentFormat());
  }
  return PlainText(payload->getBytes());
}

template <> PayloadPtr encode(const PlainText& content) {
  string buffer = content.toString();
  return make_shared<Payload>(content.getContentFormat()->getIndex(),
                              vector<uint8_t>(buffer.begin(), buffer.end()));
}
} // namespace CoAP