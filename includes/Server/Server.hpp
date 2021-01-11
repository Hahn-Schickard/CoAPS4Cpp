#ifndef __COAP_SERVER_HPP
#define __COAP_SERVER_HPP

#include "Logger.hpp"
#include "Message.hpp"
#include "Threadsafe_Containers/HashSet.hpp"
#include "Threadsafe_Containers/ResponsiveSet.hpp"

#include <future>
#include <memory>
#include <queue>
#include <string>

namespace CoAP {

using Inbox = Threadsafe::HashSet<Message>;
using InboxPtr = std::shared_ptr<Inbox>;
using Outbox = Threadsafe::ResponsiveSet<Message>;
using OutboxPtr = std::shared_ptr<Outbox>;

/**
 * @brief SocketInterface declares the public functionallity that CoAP::Server
 * will use, abtracts away network managment services
 *
 */
class SocketInterface {
public:
  virtual ~SocketInterface() = default;

  virtual void start() = 0;
  virtual void stop() = 0;
};

/**
 * @brief Manages the underlying network service, exposes processed incomming
 * messages and provides an outgoing message buffer for users to use in the
 * application layer.
 *
 */
class Server {
  using SocketInterfacePtr = std::shared_ptr<SocketInterface>;

  InboxPtr inbox_ = std::make_shared<Inbox>();
  OutboxPtr outbox_ = std::make_shared<Outbox>();
  SocketInterfacePtr socket_;
  std::shared_ptr<HaSLL::Logger> logger_;

public:
  /**
   * @brief Opens a local IPv4 socket at 5683 port
   *
   */
  Server();
  /**
   * @brief Opens a socket at a given addres and port
   *
   * @param ip_address - IPv4 or IPv6 conformant string
   * @param port_id
   */
  Server(const std::string &ip_address, unsigned int port_id);
  /**
   * @brief Opens a local socket at a given port
   *
   * @param is_IPv6_socket - specifies to open a socket with a local IPv6
   * @param port_id
   */
  Server(bool is_IPv6_socket, unsigned int port_id);

  /**
   * @brief Starts listenig on a given socket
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
   * @return std::future<void> - promised future, set when message was sent out
   */
  std::future<void> setOutgoingMessage(const Message &message);
};
} // namespace CoAP

#endif //__COAP_SERVER_HPP