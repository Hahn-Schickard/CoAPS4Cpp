#include "UriPath.hpp"
#include "HSCUL/ByteArray.hpp"

using namespace std;
using namespace HSCUL;
namespace CoAP {
UriPath::UriPath() : UriPath(string()) {}

UriPath::UriPath(string value)
    : Option(OptionNumber::URI_PATH, value.size(), true, true, true, 255),
      value_(move(value)) {}

vector<uint8_t> UriPath::getValue() {
  return toBytes(value_, ByteOrder::NetworkByteOrder);
}

string UriPath::getAsString() { return value_; }
} // namespace CoAP