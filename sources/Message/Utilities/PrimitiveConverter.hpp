#ifndef __UTILITY_PRIMITIVE_CONVERTER_HPP_
#define __UTILITY_PRIMITIVE_CONVERTER_HPP_

#ifndef LSB_NBO_FLAG
#define LSB_NBO_FLAG false
#endif

#include <algorithm>
#include <cstdint>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace utility {

inline std::string hexify(std::vector<uint8_t> bytes) {
  std::stringstream ss;
  ss << std::hex << std::setfill('0');

  for (auto it = bytes.begin(); it != bytes.end(); ++it) {
    ss << "0x" << std::setw(2) << static_cast<unsigned>(*it) << " ";
  }

  return ss.str();
}

inline size_t actualSize(size_t value) {
  if (value < std::numeric_limits<uint32_t>::max()) {
    if (value < std::numeric_limits<uint16_t>::max()) {
      if (value < std::numeric_limits<uint8_t>::max()) {
        return sizeof(uint8_t);
      } else {
        return sizeof(uint16_t);
      }
    } else {
      return sizeof(uint32_t);
    }
  } else {
    return sizeof(uint64_t);
  }
}

inline std::vector<uint8_t> toBytes(const std::string &value) {
  std::vector<uint8_t> bytes;
  if (LSB_NBO_FLAG) {
    for (auto it = value.rbegin(); it != value.rend(); it++) {
      bytes.push_back(*it);
    }
  } else {
    for (auto it = value.begin(); it != value.end(); it++) {
      bytes.push_back(*it);
    }
  }
  return bytes;
}

inline std::vector<uint8_t> toBytes(double value) {
  uint8_t *bytes = (uint8_t *)&value;
  std::vector<uint8_t> result;
  result.reserve(sizeof(bytes));
  for (size_t i = 0; i < sizeof(bytes); i++) {
    result.push_back(bytes[i]);
  }
  // not sure if this is proper LSB first inversion
  if (!LSB_NBO_FLAG) {
    reverse(result.begin(), result.end());
  }
  return result;
}

inline std::vector<uint8_t> toBytes(size_t value,
                                    size_t size = sizeof(uint64_t)) {
  std::vector<uint8_t> result;
  if (value != 0) {
    result.reserve(size);
    for (size_t i = 0; i < size; i++) {
      result.push_back(value & 0xFF);
      value = (value >> 8);
    }
    if (!LSB_NBO_FLAG) {
      // I am too lazy to think of a maths formula for this so (result.end() -
      // result.begin())/2  amount of operations will be good enough for now
      // if I used a proper algorithm for this, I could use only size amount of
      // operations
      reverse(result.begin(), result.end());
    }
    return result;
  } else {
    return std::vector<uint8_t>{0};
  }
}

inline std::vector<uint8_t> toBytes(bool value) {
  return toBytes((size_t)value, sizeof(bool));
}
inline std::vector<uint8_t> toBytes(uint16_t value) {
  return toBytes((size_t)value, actualSize(value));
}
inline std::vector<uint8_t> toBytes(uint32_t value) {
  return toBytes((size_t)value, actualSize(value));
}
inline std::vector<uint8_t> toBytes(int64_t value) {
  return toBytes((size_t)value, actualSize(value));
}
} // namespace utility

#endif //__UTILITY_PRIMITIVE_CONVERTER_HPP_