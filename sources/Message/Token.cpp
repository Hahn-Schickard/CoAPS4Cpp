#include "Token.hpp"

#include "HSCUL/ByteArray.hpp"
#include "HSCUL/String.hpp"

#include <random>

using namespace std;
using namespace HSCUL;

namespace CoAP {
static constexpr uint8_t MAX_BYTE_VALUE = 255;
static constexpr uint8_t MAX_TOKEN_SIZE = 8;

Token::TokenSize generateTokenSize() {
  random_device randomization_device;
  mt19937 generator(randomization_device());

  uniform_int_distribution<> token_size_value(0, MAX_TOKEN_SIZE);
  return static_cast<Token::TokenSize>(token_size_value(generator));
}

Token::Token() : Token(generateTokenSize()) {}

Token::Token(TokenSize token_size) {
  if (token_size != TokenSize::_0) {
    random_device randomization_device;
    mt19937 generator(randomization_device());

    uniform_int_distribution<> token_part_value(0, MAX_BYTE_VALUE);
    auto vector_size = static_cast<uint8_t>(token_size);
    bytes_ = vector<uint8_t>(vector_size);
    for (int i = 0; i < vector_size; i++) {
      bytes_[i] = token_part_value(generator);
    }
  }
}

Token::Token(vector<uint8_t> bytes) {
  if (bytes.size() > MAX_TOKEN_SIZE) {
    string error_msg = "Given byte array of " + to_string(bytes.size()) +
                       " bytes exceeds maximum token size of 8 bytes";
    throw overflow_error(error_msg);
  }
  bytes_ = setByteOrder(bytes, ByteOrder::NetworkByteOrder);
}

vector<uint8_t> Token::encode() const { return getBytes(true); }

vector<uint8_t> Token::getBytes(bool as_nbo) const {
  if (as_nbo) {
    return setByteOrder(bytes_, ByteOrder::NetworkByteOrder);
  } else {
    return bytes_;
  }
}

string Token::hexify() const { return HSCUL::hexify(bytes_); }

size_t Token::hash() const { return std::hash<vector<uint8_t>>{}(bytes_); }

uint8_t Token::size() const { return bytes_.size(); }

Token::TokenSize Token::tokenSize() const {
  return static_cast<TokenSize>(size());
}

} // namespace CoAP

namespace std {
size_t hash<CoAP::Token>::operator()(CoAP::Token &value) const {
  return value.hash();
}
} // namespace std