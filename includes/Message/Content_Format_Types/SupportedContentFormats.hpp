#ifndef __COAP_SUPPROTED_CONTENT_FORMAT_TYPES_HPP
#define __COAP_SUPPROTED_CONTENT_FORMAT_TYPES_HPP

#include <cstdint>
#include <map>
#include <string>
#include <tuple>

namespace CoAP {
/**
 * @addtogroup CoAP_Content_Format
 * @{
 */

/**
 * @brief Provides an expandable compile time ContentFormat definition modelling
 * for CoAP::ContentFormat option values
 *
 * Inspired by Nico Brailovsky's blog series:
 * C++ template metaprogramming introduction
 * https://monoinfinito.wordpress.com/series/introduction-to-c-template-metaprogramming/
 *
 * Kudos to Matt Bierner @stackoverflow for a nice string literal as data type
 * declaration https://stackoverflow.com/a/28209546/4371473
 *
 */
namespace ContentFormatEncodings {

/**
 * @brief Declares string data type encoding
 *
 * @tparam characters
 */
template <char... characters>
using char_sequence = std::integer_sequence<char, characters...>;

/**
 * @brief Defines a way to convert string literal data into a
 * ContentFormatEncodings::char_sequence data type encoding
 *
 * @tparam T
 * @tparam characters
 * @return constexpr char_sequence<characters...>
 */
template <typename T, T... characters>
constexpr char_sequence<characters...> operator""_name() {
  return {};
}

/**
 * @brief Forward declaration for ContentFormatEncoding data type encoding
 *
 * @tparam int16_t CoAP::ContentFormat index
 * @tparam typename CoAP::ContentFormat name
 */
template <uint16_t, typename> struct ContentFormatEncoding;

/**
 * @brief Specialization of
 * ContentFormatEncodings::ContentFormatEncoding that accepts index
 * and a ContentFormatEncodings::char_sequence as arguments
 *
 * @tparam INDEX CoAP::ContentFormat index
 * @tparam characters CoAP::ContentFormat name
 */
template <uint16_t INDEX, char... characters>
struct ContentFormatEncoding<INDEX, char_sequence<characters...>> {
  static const uint16_t index = INDEX;

  /**
   * @brief Defines a way of conferting
   * ContentFormatEncodings::char_sequence data type into a string
   *
   * @return const char*
   */
  static const char *toString() {
    static constexpr char str[sizeof...(characters) + 1] = {characters...,
                                                            '\0'};
    return str;
  }
};

/**
 * @brief UTF-8 Encoding as defined in RFC2046; RFC3676 and RFC5147
 *
 */
typedef ContentFormatEncoding<0, decltype("Plain Text"_name)> PlainText;

/**
 * @brief Constrained RESTful Environments Link Format Encoding as defined in
 * RFC6690
 *
 */
typedef ContentFormatEncoding<40, decltype("CoRE Link"_name)> CoRE_Link;

/**
 * @brief A vector of bytes as defined in RFC2045 and RFC2046 standards
 *
 */
typedef ContentFormatEncoding<42, decltype("Octet Stream"_name)> Octet_Stream;
} // namespace ContentFormatEncodings

/**
 * @brief Supported Content Format type container, holds
 * ContentFormatEncodings::ContentFormatEncoding index value and
 * format name encoding map entries
 *
 */
class SupportedContentFormats {
  static std::map<uint16_t, std::string> index_name_map_;

public:
  template <uint16_t Index, typename Name>
  using EncodedContentFormat =
      struct ContentFormatEncodings::ContentFormatEncoding<Index, Name>;

  /**
   * @brief Tries to add a new supported content format type to the map of
   * supported content formats.
   *
   * Returns false if content format is already supported
   *
   * Example:
   * @code
   * SupportedContentFormats::addNewContentFormatType<ContentFormatEncodings::PlainText>();
   * @endcode
   *
   * @tparam EncodedContentFormat
   * ContentFormatEncodings::ContentFormatEncoding
   * @return true
   * @return false
   */
  template <typename EncodedContentFormat>
  static bool addNewContentFormatType() {
    uint16_t index = EncodedContentFormat::index;
    std::string name(EncodedContentFormat::toString());
    return index_name_map_.try_emplace(index, name).second;
  }

  /**
   * @brief Returns a tuple containing supported content format index and name
   * based on a given index,
   *
   * Bool value denotes if a given index relates to a content format
   *
   * @param index
   * @return std::tuple<bool, uint16_t, std::string>
   */
  static std::tuple<bool, uint16_t, std::string>
  getSupportedContentFormat(uint16_t index);

  /**
   * @brief Returns all of the currently supported content formats.
   * Returned map is a copy and modifing it will not change the currently
   * supported content format map
   *
   * @return std::map<uint16_t, std::string>
   */
  static const std::map<uint16_t, std::string> getSupportedContentFormats();
};
/** @}*/
} // namespace CoAP
#endif //__COAP_SUPPROTED_CONTENT_FORMAT_TYPES_HPP