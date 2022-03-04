#include "SupportedContentFormats.hpp"
#include <limits>

using namespace std;

namespace CoAP {
tuple<bool, uint16_t, string>
SupportedContentFormats::getSupportedContentFormat(uint16_t index) {
  auto it = index_name_map_.find(index);
  if (it != index_name_map_.end()) {
    return make_tuple(true, it->first, it->second);
  } else {
    return make_tuple(false, numeric_limits<uint16_t>::max(), string());
  }
}

const std::map<uint16_t, std::string>
SupportedContentFormats::getSupportedContentFormats() {
  return index_name_map_;
}

map<uint16_t, string> SupportedContentFormats::index_name_map_;
} // namespace CoAP