#ifndef __COAP_SERVER_HPP
#define __COAP_SERVER_HPP

#include "InboxWrapper.hpp"
#include "Logger.hpp"
#include "Message.hpp"

#include <future>
#include <memory>
#include <queue>
#include <string>

namespace CoAP {

using InboxPtr = std::shared_ptr<Inbox>;

/**
 * @brief SocketServiceInterface declares the public functionality that
 * CoAP::Socket will use, abstracts away network management services
 *
 */
class SocketServiceInterface {
public:
  virtual ~SocketServiceInterface() = default;

  virtual void start() = 0;
  virtual void stop() = 0;

  virtual std::future<size_t> send(MessagePtr message) = 0;
};

/**
 * @brief Manages the underlying network service, exposes processed incoming
 * messages and provides an outgoing message buffer for users to use in the
 * application layer.
 *
 */
class Socket {
  using SocketInterfacePtr = std::unique_ptr<SocketServiceInterface>;

  FIFOBufferPtr inbox_ = std::make_shared<FIFOBuffer>();
  InboxPtr inbox_ptr_ = std::make_shared<Inbox>(inbox_);
  SocketInterfacePtr socket_;
  std::shared_ptr<HaSLL::Logger> logger_;

public:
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
   * @brief Returns the internal Inbox buffer
   *
   * @return InboxPtr
   */
  InboxPtr getInbox();

  /**
   * @brief Set and outgoing message with a promised future value when message
   * has been sent
   *
   * @param message
   * @return std::future<size> - promised future, set when message was sent out
   */
  std::future<size_t> send(MessagePtr message);
};

using SocketPtr = std::shared_ptr<Socket>;
} // namespace CoAP

#endif //__COAP_SERVER_HPP