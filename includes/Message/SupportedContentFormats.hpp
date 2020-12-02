#ifndef __COAP_SUPPROTED_CONTENT_FORMAT_TYPES_HPP
#define __COAP_SUPPROTED_CONTENT_FORMAT_TYPES_HPP

#include <cstdint>
#include <map>
#include <string>
#include <tuple>

namespace CoAP {

/**
 * @brief Provides an expandable compile time ContentFormat definition modelling
 * for CoAP::ContentFormat option values
 *
 * Inspired by Nico Brailovsky's blog seriers:
 * C++ template metaprogramming introduction
 * https://monoinfinito.wordpress.com/series/introduction-to-c-template-metaprogramming/
 *
 * Kudos to Matt Bierner @stackoverflow for a nice string literal as data type
 * declaration https://stackoverflow.com/a/28209546/4371473
 *
 */
namespace SupportedContentFormatTypes {

/**
 * @brief Declares string data type encoding
 *
 * @tparam characters
 */
template <char... characters>
using char_sequence = std::integer_sequence<char, characters...>;

/**
 * @brief Defines a way to convert string literal data into a
 * SupportedContentFormatTypes::char_sequence data type encoding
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
 * @brief Forward declaration for SupportedContentFormatType data type encoding
 *
 * @tparam int16_t CoAP::ContentFormat index
 * @tparam typename CoAP::ContentFormat name
 */
template <uint16_t, typename> struct SupportedContentFormatType;

/**
 * @brief Specialization of
 * SupportedContentFormatTypes::SupportedContentFormatType that accepts index
 * and a SupportedContentFormatTypes::char_sequence as arguments
 *
 * @tparam INDEX CoAP::ContentFormat index
 * @tparam characters CoAP::ContentFormat name
 */
template <uint16_t INDEX, char... characters>
struct SupportedContentFormatType<INDEX, char_sequence<characters...>> {
  static const uint16_t index = INDEX;

  /**
   * @brief Defines a way of conferting
   * SupportedContentFormatTypes::char_sequence data type into a string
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
typedef SupportedContentFormatType<0, decltype("Plain Text"_name)> PlainText;

/**
 * @brief Constrained RESTful Environments Link Format Encoding as defined in
 * RFC6690
 *
 */
typedef SupportedContentFormatType<40, decltype("CoRE Link"_name)> CoRE_Link;
} // namespace SupportedContentFormatTypes

/**
 * @brief Supported Content Format type container, holds
 * SupportedContentFormatTypes::SupportedContentFormatType index value and
 * format name encoding map entries
 *
 */
class SupportedContentFormats {
  static std::map<uint16_t, std::string> index_name_map_;

public:
  template <uint16_t Index, typename Name>
  using EncodedContentFormat =
      struct SupportedContentFormatTypes::SupportedContentFormatType<Index,
                                                                     Name>;

  /**
   * @brief Tries to add a new supported content format type to the map of
   * supported content formats.
   *
   * Returns false if content format is already supported
   *
   * @tparam EncodedContentFormat
   * SupportedContentFormatTypes::SupportedContentFormatType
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
   * @brief Returns a tupple containig supported content format index and name
   * based on a given index,
   *
   * Bool value denotes if a given index relates to a content format
   *
   * @param index
   * @return std::tuple<bool, uint16_t, std::string>
   */
  static std::tuple<bool, uint16_t, std::string>
  getSupportedContentFormat(uint16_t index) {
    auto it = index_name_map_.find(index);
    if (it != index_name_map_.end()) {
      return std::make_tuple(true, it->first, it->second);
    } else {
      return std::make_tuple(false, std::numeric_limits<uint16_t>::max(),
                             std::string());
    }
  }
};

std::map<uint16_t, std::string> SupportedContentFormats::index_name_map_;

bool dummy_flag1 = SupportedContentFormats::addNewContentFormatType<
    SupportedContentFormatTypes::PlainText>();
bool dummy_flag2 = SupportedContentFormats::addNewContentFormatType<
    SupportedContentFormatTypes::CoRE_Link>();

} // namespace CoAP
#endif //__COAP_SUPPROTED_CONTENT_FORMAT_TYPES_HPP