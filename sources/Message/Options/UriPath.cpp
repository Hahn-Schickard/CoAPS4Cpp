#include "UriPath.hpp"
#include "HSCUL/ByteArray.hpp"

using namespace std;
using namespace HSCUL;
namespace CoAP {
UriPath::UriPath() : UriPath(string()) {}

UriPath::UriPath(string value)
    : Option(OptionNumber::URI_PATH, true, true, true, value.size(), 255),
      value_(move(value)) {}

vector<uint8_t> UriPath::encode() {
  return toBytes(value_, ByteOrder::NetworkByteOrder);
}

string UriPath::getValueAsString() { return value_; }

string UriPath::getValue() { return value_; }
} // namespace CoAP