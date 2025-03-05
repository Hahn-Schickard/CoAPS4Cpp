#ifndef __COAP_OPTION_DEFINITIONS_HPP
#define __COAP_OPTION_DEFINITIONS_HPP

#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace CoAP {
/**
 * @defgroup CoAP_Options Option Definitions
 * Contains all of the natively supported Option types as well as their
 * encoders and various utility functions to simplify working with Option
 * entities
 * @addtogroup CoAP_Options
 * @{
 */

enum class OptionNumber : uint16_t {
  Reserved = 0, /*!< RFC7252 */
  If_Match = 1, /*!< RFC7252 */
  URI_Host = 3, /*!< RFC7252 */
  ETag = 4, /*!< RFC7252 */
  If_None_Match = 5, /*!< RFC7252 */
  Observe = 6, /*!< RFC7641 */
  URI_Port = 7, /*!< RFC7252 */
  Location_Path = 8, /*!< RFC7252 */
  OScore = 9, /*!< RFC8613 */
  URI_Path = 11, /*!< RFC7252 */
  Content_Format = 12, /*!< RFC7252 */
  Max_Age = 14, /*!< RFC7252 */
  URI_Query = 15, /*!< RFC7252 */
  Accept = 17, /*!< RFC7252 */
  Location_Query = 20, /*!< RFC7252 */
  Block_2 = 23, /*!< RFC7959 */
  Block_1 = 27, /*!< RFC7959 */
  Size_2 = 28, /*!< RFC7959 */
  Proxy_URI = 35, /*!< RFC7252 */
  Proxy_Scheme = 39, /*!< RFC7252 */
  Size_1 = 60, /*!< RFC7252 */
  No_Response = 258 /*!< RFC7967 */
};

std::string toString(OptionNumber option);

class Option {
  OptionNumber option_number_ = OptionNumber::Reserved;
  bool critical_ = false;
  bool repeatable_ = false;
  bool unsafe_ = false;

protected:
  size_t option_size_ = 0;
  const size_t max_size_ = 0;

public:
  Option() = default;
  Option(OptionNumber option_number, bool critical, bool repeatable,
      bool unsafe, size_t option_size, size_t max_size);
  virtual ~Option() = default;

  friend bool operator==(const Option& lhs, const Option& rhs);

  /**
   * @brief Encodes the actual option value into a byte array (NOT THE OPTION
   * ITSELF).
   *
   * Default implementation returns an empty byte array
   *
   * @attention Resulting byte array will be set in Network Byte Order
   *
   * @return std::vector<uint8_t>
   */
  virtual std::vector<uint8_t> encode() const;

  /**
   * @brief Returns the value of the actual option as a human readable string
   *
   * Default implementation returns an empty string
   *
   * @return std::string
   */
  virtual std::string getValueAsString() const;

  OptionNumber getOptionNumber() const;
  size_t size() const;
  bool isCritical() const;
  bool isRepeatable() const;
  bool isUnsafe() const;
};

using OptionPtr = std::shared_ptr<Option>;
using Options = std::multimap<OptionNumber, OptionPtr>;
/** @}*/
} // namespace CoAP

namespace std {
/**
 * @ingroup  CoAP_Options
 */
template <> struct hash<CoAP::Option> {
  size_t operator()(const CoAP::Option& value) const;
};
} // namespace std
#endif //__COAP_OPTION_DEFINITIONS_HPP
