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
  RESERVED = 0,        /*!< RFC7252 */
  IF_MATCH = 1,        /*!< RFC7252 */
  URI_HOST = 3,        /*!< RFC7252 */
  ETAG = 4,            /*!< RFC7252 */
  IF_NONE_MATCH = 5,   /*!< RFC7252 */
  OBSERVE = 6,         /*!< RFC7641 */
  URI_PORT = 7,        /*!< RFC7252 */
  LOCATION_PATH = 8,   /*!< RFC7252 */
  OSCORE = 9,          /*!< RFC8613 */
  URI_PATH = 11,       /*!< RFC7252 */
  CONTENT_FORMAT = 12, /*!< RFC7252 */
  MAX_AGE = 14,        /*!< RFC7252 */
  URI_QUERY = 15,      /*!< RFC7252 */
  ACCEPT = 17,         /*!< RFC7252 */
  LOCATION_QUERY = 20, /*!< RFC7252 */
  BLOCK_2 = 23,        /*!< RFC7959 */
  BLOCK_1 = 27,        /*!< RFC7959 */
  SIZE_2 = 28,         /*!< RFC7959 */
  PROXY_URI = 35,      /*!< RFC7252 */
  PROXY_SCHEME = 39,   /*!< RFC7252 */
  SIZE_1 = 60,         /*!< RFC7252 */
  NO_RESPONSE = 258    /*!< RFC7967 */
};

std::string toString(OptionNumber option);

class Option {
  OptionNumber option_number_ = OptionNumber::RESERVED;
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

  friend bool operator==(const Option &lhs, const Option &rhs);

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
  size_t operator()(const CoAP::Option &value) const;
};
} // namespace std
#endif //__COAP_OPTION_DEFINITIONS_HPP
