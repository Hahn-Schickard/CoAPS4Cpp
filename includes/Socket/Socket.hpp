#ifndef __COAP_SERVER_HPP
#define __COAP_SERVER_HPP

#include "Message.hpp"

#include <functional>
#include <future>
#include <memory>
#include <queue>
#include <string>

namespace CoAP {

struct MessageAlreadyDispatched : std::runtime_error {
  MessageAlreadyDispatched(MessagePtr message);

  MessagePtr message_;
};

/**
 * @brief SocketServiceInterface declares the public functionality that
 * CoAP::Socket will use, abstracts away network management services
 *
 */
struct SocketServiceInterface {
  using ReceptionHandler = std::function<void(MessagePtr)>;

  SocketServiceInterface(ReceptionHandler handler) : handler_(handler) {}

  virtual ~SocketServiceInterface() = default;

  virtual void start() = 0;
  virtual void stop() = 0;

  virtual std::future<MessagePtr> request(MessagePtr message) = 0;
  virtual void respond(MessagePtr message) = 0;

protected:
  ReceptionHandler handler_;
};

/**
 * @brief Manages the underlying network service, exposes processed incoming
 * messages and provides an outgoing message buffer for users to use in the
 * application layer.
 *
 */
struct Socket {
  /**
   * @brief Opens a local IPv4 socket at 5683 port
   *
   */
  Socket();
  /**
   * @brief Opens a socket at a given addres and port
   *
   * @param ip_address - IPv4 or IPv6 conformant string
   * @param port_id
   */
  Socket(const std::string &ip_address, unsigned int port_id);
  /**
   * @brief Opens a local socket at a given port
   *
   * @param is_IPv6_socket - specifies to open a socket with a local IPv6
   * @param port_id
   */
  Socket(bool is_IPv6_socket, unsigned int port_id);

  /**
   * @brief Starts listening on a given socket
   *
   * @throw May throw an unhandled exception from the socket service
   */
  void start();

  /**
   * @brief Stops all assigned tasks on a given socket and closes it
   *
   * Blocks until assigned tasks complete.
   */
  void stop();

  /**
   * @brief
   *
   * @throws MessageAlreadyDispatched
   *
   * @param message
   * @return std::future<MessagePtr>
   */
  std::future<MessagePtr> request(MessagePtr message);

  void respond(MessagePtr message);

  virtual void handleReceived(MessagePtr message);

private:
  using SocketInterfacePtr = std::unique_ptr<SocketServiceInterface>;

  SocketInterfacePtr socket_;
};

using SocketPtr = std::shared_ptr<Socket>;
} // namespace CoAP

#endif //__COAP_SERVER_HPP