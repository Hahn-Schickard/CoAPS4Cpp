
#include "OctetStream.hpp"

using namespace std;

namespace CoAP {

// NOLINTNEXTLINE(readability-magic-numbers)
OctetStream::OctetStream() : ContentFormatType(42) {}

OctetStream::OctetStream(const vector<uint8_t>& bytestream)
// NOLINTNEXTLINE(readability-magic-numbers)
    : ContentFormatType(42), bytes_(bytestream) {}

vector<uint8_t> OctetStream::getValue() const { return bytes_; }

template <> OctetStream decode(const PayloadPtr& payload) {
  // NOLINTNEXTLINE(readability-magic-numbers)
  if (payload->getContentFormat()->getIndex() != 42) {
    throw WrongContentFormatTypeDecoder("Octet Stream",
                                        payload->getContentFormat());
  }
  return OctetStream(payload->getBytes());
}

template <> PayloadPtr encode(const OctetStream& content) {
  return make_shared<Payload>(content.getContentFormat()->getIndex(),
                              content.getValue());
}
} // namespace CoAP
