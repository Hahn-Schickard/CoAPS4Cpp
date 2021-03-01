#ifndef __UTILITY_PRIMITIVE_CONVERTER_HPP_
#define __UTILITY_PRIMITIVE_CONVERTER_HPP_

#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

namespace utility {

inline uint8_t actualSize(size_t value) {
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
  for (auto it = value.cbegin(); it != value.cend(); ++it)
    bytes.push_back(*it);
  return bytes;
}

inline std::vector<uint8_t> toBytes(double value) {
  uint8_t *bytes = (uint8_t *)&value;
  std::vector<uint8_t> result;
  result.reserve(sizeof(bytes));
  for (size_t i = 0; i < sizeof(bytes); i++) {
    result.push_back(bytes[i]);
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
    return result;
  } else {
    return std::vector<uint8_t>{0};
  }
}

inline std::vector<uint8_t> toBytes(bool value) {
  return toBytes((size_t)value, sizeof(bool));
}
inline std::vector<uint8_t> toBytes(uint16_t value) {
  return toBytes((size_t)value, sizeof(uint16_t));
}
inline std::vector<uint8_t> toBytes(uint32_t value) {
  return toBytes((size_t)value, sizeof(uint32_t));
}
inline std::vector<uint8_t> toBytes(int64_t value) {
  return toBytes((size_t)value);
}
} // namespace utility

#endif //__UTILITY_PRIMITIVE_CONVERTER_HPP_