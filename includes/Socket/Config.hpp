#ifndef __COAP_SOCKET_CONFIG_HPP
#define __COAP_SOCKET_CONFIG_HPP

#include <chrono>
#include <optional>
#include <string>

namespace CoAP {
/**
 * @addtogroup CoAP_Socket
 * @{
 */

/**
 * @brief CoAP Socket configuration options
 *
 */
struct Configuration {
  std::optional<std::string> address_ = std::nullopt;
  bool ipv6_ = false;
  unsigned int port_ = 5683;
  std::optional<int> send_timeout_ = std::nullopt;
};

Configuration getConfig(const std::string& filepath);
/** @}*/
} // namespace CoAP
#endif //__COAP_SOCKET_CONFIG_HPP