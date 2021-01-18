
#include "OctetStream.hpp"

using namespace std;

namespace CoAP {

OctetStream::OctetStream() : ContentFormatType(42) {}

OctetStream::OctetStream(vector<uint8_t> bytestream)
    : ContentFormatType(42), bytes_(bytestream) {}

vector<uint8_t> OctetStream::getValue() { return bytes_; }

template <> OctetStream decode(PayloadPtr payload) {
  if (payload->getContentFormat()->getIndex() != 42) {
    throw WrongContentFormatTypeDecoder("Octet Stream",
                                        payload->getContentFormat());
  }
  return OctetStream(payload->getBytes());
}

template <> PayloadPtr encode(OctetStream content) {
  return make_shared<Payload>(content.getContentFormat()->getIndex(),
                              content.getValue());
}
} // namespace CoAP
