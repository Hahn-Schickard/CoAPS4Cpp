#include "UriPath.hpp"
#include "HSCUL/ByteArray.hpp"

using namespace std;
using namespace HSCUL;
namespace CoAP {
UriPath::UriPath() : UriPath(string()) {}

UriPath::UriPath(const string& value)
    // NOLINTNEXTLINE(readability-magic-numbers)
    : Option(OptionNumber::URI_PATH, true, true, true, value.size(), 255),
      value_(value) {}

vector<uint8_t> UriPath::encode() const { return toBytes(value_); }

string UriPath::getValueAsString() const { return value_; }

string UriPath::getValue() const { return value_; }
} // namespace CoAP