#ifndef __COAP_OPTION_OBSERVE_DEFINITION_HPP
#define __COAP_OPTION_OBSERVE_DEFINITION_HPP

#include "Option.hpp"

#include <cstdint>
#include <string>

namespace CoAP {
/**
 * @addtogroup CoAP_Options
 * @{
 */

/**
 * @brief Indicates a request to Register/Deregister an observer for a given
 * resource in MessageType::CONFIRMABLE CodeType::GET requests OR a value of a
 * registed observer with a given freshness ID in MessageType::NON_CONFIRMABLE
 * notifciation
 *
 */
class Observe : public Option {
  uint32_t value_;

public:
  /**
   * @brief Sets the value to 0 (register or start serial number)
   *
   */
  Observe();

  /**
   * @brief Sets the observe value to a given integer.
   *
   * If this option is ment for MessageType::CONFIRMABLE CodeType::GET request,
   the value SHOULD be
   * either 0 for Register or 1 for Deregister.
   *
   * If this option is ment for MessageType::NON_CONFIRMABLE notification, the
   * value should be set to 24 least significant bits of a strictly increasing
   * sequence number that indicates the freshness of the notification.
   *
   * @attention This constructor does not check if input is ment for Observe
   * request or Observe notification. It is up to the user to provide the
   * correct value for the required use case.
   *
   * @param value
   */
  Observe(size_t value);

  /**
   * @brief Converts an array of bytes to a uint32_t that will be used as
   * observe notification serial number (in case of MessageType::NON_CONFIRMABLE
   * messages) or register/deregister value (in case of MessageType::CONFIRMABLE
   * CodeType::GET request)
   *
   * @attention Given byte array is assumed to be already set in host byte order
   * @attention This constructor does not check if input is ment for Observe
   * request or Observe notification. It is up to the user to provide the
   * correct value for the required use case.
   *
   * @throws std::overflow_error if a given byte array exceeds 3 Bytes (24-bits)
   *
   * @param bytes
   */
  Observe(const std::vector<uint8_t>& value);

  std::vector<uint8_t> encode() const final;
  std::string getValueAsString() const final;

  uint32_t getValue() const;
};

using ObservePtr = std::shared_ptr<Observe>;

/**
 * @brief Returns the freshest Observer from two given Observer options.
 *
 * @attention This function is ment to be used when Option value was set for
 * MessageType::NON_CONFIRMABLE, AKA Notification. Values set for
 * MessageType::CONFIRMABLE CodeType::GET messages MUST be 0 for register
 * or 1 for deregister.
 *
 * @see RFC7641 section 3.4 at
 * https://www.rfc-editor.org/rfc/rfc7641.html#section-3.4 for detailed
 * explanation
 *
 * @param cashed
 * @param cash_timestamp
 * @param incoming
 * @param incoming_timestamp
 * @return ObservePtr
 */
ObservePtr freshest(const ObservePtr& cashed, time_t cash_timestamp,
                    const ObservePtr& incoming, time_t incoming_timestamp);

/** @}*/
} // namespace CoAP

#endif //__COAP_OPTION_OBSERVE_DEFINITION_HPP