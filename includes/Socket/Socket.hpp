#ifndef __COAP_SERVER_HPP
#define __COAP_SERVER_HPP

#include "Config.hpp"
#include "Message.hpp"

#include <chrono>
#include <functional>
#include <future>
#include <memory>
#include <queue>
#include <string>

namespace CoAP {
/**
 * @defgroup CoAP_Socket Socket Definitions
 * Contains the main interface definition, it's configuration as well as
 * custom exception types that may be thrown when using the interface
 * @addtogroup CoAP_Socket
 * @{
 */
struct MessageAlreadyDispatched : std::runtime_error {
  MessageAlreadyDispatched(const MessagePtr& message);

  MessagePtr message_;
};

struct RequestNotFound : std::runtime_error {
  RequestNotFound(const MessagePtr& message);

  MessagePtr message_;
};

struct RequestCanceled : std::runtime_error {
  RequestCanceled(const MessagePtr& message);

  MessagePtr message_;
};

struct FailedToDespatchMessage : std::runtime_error {
  FailedToDespatchMessage(const MessagePtr& message);
  FailedToDespatchMessage(const MessagePtr& message, const std::exception& ex);

  MessagePtr message_;
};

struct NotARequest : std::logic_error {
  NotARequest(const MessagePtr& message);

  MessagePtr message_;
};

struct NotANotification : std::logic_error {
  NotANotification(const MessagePtr& message);

  MessagePtr message_;
};

struct NotAResponse : std::logic_error {
  NotAResponse(const MessagePtr& message);

  MessagePtr message_;
};

/**
 * @brief SocketServiceInterface declares the public functionality that the
 * internal implementation of CoAP::Socket will use, abstracts away network
 * management services
 *
 */
struct SocketServiceInterface {
  using ApplicationCallback = std::function<void(const MessagePtr&)>;

  SocketServiceInterface(
      ApplicationCallback handler, std::chrono::milliseconds send_timeout)
      : handler_(handler), delay_(send_timeout) {}

  virtual ~SocketServiceInterface() = default;

  virtual void start() = 0;
  virtual void stop() = 0;

  virtual std::future<MessagePtr> request(const MessagePtr& message) = 0;
  virtual void cancelRequest(const MessagePtr& message) = 0;
  virtual void respond(const MessagePtr& message) = 0;

  virtual std::string getAddress() = 0;
  virtual std::size_t getPort() = 0;

protected:
  ApplicationCallback handler_;
  std::chrono::milliseconds delay_;
};

/**
 * @brief Manages the underlying network service and provides a
 *
 */
struct Socket {
  /**
   * @brief A Callback function object that will be used, when CoAP::Socket is
   * constructed in a stand alone fashion.
   *
   */
  using ApplicationCallback = SocketServiceInterface::ApplicationCallback;
  using ApplicationCallbackPtr = std::unique_ptr<ApplicationCallback>;

  /**
   * @brief Used when implementing default ctor for inheriting child class.
   * Opens a local IPv4 socket at 5683 port
   *
   */
  Socket();

  /**
   * @brief Used as a stand-alone class. Opens a local IPv4 socket at 5683 port
   * and uses provided application callback instead of void
   * handleReceived(MessagePtr) impelemtnation
   *
   * @param application_callback
   */
  Socket(ApplicationCallbackPtr application_callback);

  /**
   * @brief Used as a stand-alone class. Opens a socket at a given addres, port
   * and a amount of time before a send command times out
   *
   * @param send_timeout
   * @param ip_address
   * @param port_id
   */
  Socket(ApplicationCallbackPtr application_callback,
      std::chrono::milliseconds send_timeout, const std::string& ip_address,
      unsigned int port_id);

  /**
   * @brief Used as a stand-alone class. Opens a socket at a given addres, port
   * and a amount of time before a send command times out
   *
   * @param application_callback
   * @param send_timeout
   * @param ip_address
   * @param port_id
   */
  Socket(ApplicationCallbackPtr application_callback,
      std::chrono::milliseconds send_timeout, const char* ip_address,
      unsigned int port_id);

  /**
   * @brief Used when implementing a parametrized ctor for inheriting child
   * class. Opens a socket at a given addres, port and a amount of time before a
   * send command times out
   *
   * @param send_timeout
   * @param ip_address
   * @param port_id
   */
  Socket(std::chrono::milliseconds send_timeout, const std::string& ip_address,
      unsigned int port_id);

  /**
   * @brief Used when implementing a parametrized ctor for inheriting child
   * class. Opens a socket at a given addres, port and a amount of time before a
   * send command times out
   *
   * @param send_timeout
   * @param ip_address
   * @param port_id
   */
  Socket(std::chrono::milliseconds send_timeout, const char* ip_address,
      unsigned int port_id);

  /**
   * @brief Used as a stand-alone class. Opens a socket at a given addres and
   * port
   *
   * @param ip_address - IPv4 or IPv6 conformant string
   * @param port_id
   */
  Socket(ApplicationCallbackPtr application_callback,
      const std::string& ip_address, unsigned int port_id);

  /**
   * @brief Used as a stand-alone class. Opens a socket at a given addres and
   * port
   *
   * @param application_callback
   * @param ip_address
   * @param port_id
   */
  Socket(ApplicationCallbackPtr application_callback, const char* ip_address,
      unsigned int port_id);

  /**
   * @brief Used when implementing a parametrized ctor for inheriting child
   * class. Opens a socket at a given addres and port
   *
   * @param ip_address - IPv4 or IPv6 conformant string
   * @param port_id
   */
  Socket(const std::string& ip_address, unsigned int port_id);

  /**
   * @brief Used when implementing a parametrized ctor for inheriting child
   * class. Opens a socket at a given addres and port
   *
   * @param ip_address
   * @param port_id
   */
  Socket(const char* ip_address, unsigned int port_id);

  /**
   * @brief Used as a stand-alone class. Opens a socket at a given addres, port
   * and a amount of time before a send command times out
   *
   * @param send_timeout
   * @param is_IPv6_socket
   * @param port_id
   */
  Socket(ApplicationCallbackPtr application_callback,
      std::chrono::milliseconds send_timeout, bool is_IPv6_socket,
      unsigned int port_id);

  /**
   * @brief Used when implementing a parametrized ctor for inheriting child
   * class. Opens a socket at a given addres, port and a amount of time before a
   * send command times out
   *
   * @param send_timeout
   * @param is_IPv6_socket
   * @param port_id
   */
  Socket(std::chrono::milliseconds send_timeout, bool is_IPv6_socket,
      unsigned int port_id);

  /**
   * @brief Used as a stand-alone class. Opens a local socket at a given port
   *
   * @param is_IPv6_socket - specifies to open a socket with a local IPv6
   * @param port_id
   */
  Socket(ApplicationCallbackPtr application_callback, bool is_IPv6_socket,
      unsigned int port_id);

  /**
   * @brief Used when implementing a parametrized ctor for inheriting child
   * class. Opens a local socket at a given port
   *
   * @param is_IPv6_socket - specifies to open a socket with a local IPv6
   * @param port_id
   */
  Socket(bool is_IPv6_socket, unsigned int port_id);

  /**
   * @brief Used when implementing a parametrized ctor for inheriting child
   * class. Uses a given filepath to create a CoAP::Configuration class and then
   * call Socket(const Configuration &config) ctor. If filepath does not point
   * to a valid configuration file, uses default CoAP::Configuration
   *
   * @param filepath
   */
  Socket(const std::string& filepath);

  /**
   * @brief Used as a stand-alone class. Uses a given filepath to create a
   * CoAP::Configuration class and then call Socket(const Configuration &config)
   * ctor. If filepath does not point to a valid configuration file, uses
   * default CoAP::Configuration
   *
   * @param application_callback
   * @param filepath
   */
  Socket(
      ApplicationCallbackPtr application_callback, const std::string& filepath);

  /**
   * @brief Used when implementing a parametrized ctor for inheriting child
   * class. Uses a given configuration file to choose the correct ctor
   *
   * @param config
   */
  Socket(const Configuration& config);

  /**
   * @brief Used as a stand-alone class. Uses a given configuration file to
   * choose the correct ctor
   *
   * @param application_callback
   * @param config
   */
  Socket(
      ApplicationCallbackPtr application_callback, const Configuration& config);

  ~Socket();

  /**
   * @brief Starts executing assigned tasks (listening to incoming messages,
   * sending messages, calling the application layer to handle messages)
   *
   * @throw May throw an unhandled exception from the socket service
   */
  void start();

  /**
   * @brief Stops all assigned tasks on a given socket and closes it.
   *
   * Blocks until assigned tasks complete.
   */
  void stop();

  /**
   * @brief Used by the Application to send a request (Confirmable message type)
   * with the expectation to receive a response. Response will be set when the
   * corresponding message was received by the underlying socket.
   *
   * @throws FailedToDespatchMessage when internal socket could not send a
   * message within alloted time
   * @throws MessageAlreadyDispatched when a given message has already been
   * requested
   * @throws NotARequest if a given message is not of MessageType::CONFIRMABLE
   * type
   *
   * @param message request
   * @return std::future<MessagePtr> response
   */
  std::future<MessagePtr> request(const MessagePtr& message);

  /**
   * @brief Used by the application to cancel an already issued request that has
   * not been yet handeled. The linked future will receive RequestCanceled
   * exception to indicate this to the original caller.
   *
   * @throws RequestNotFound if a given message could not be found in the
   * request queue.
   * @throws NotARequest if a given message is not of MessageType::CONFIRMABLE
   * type
   *
   * @param message issued request
   */
  void cancelRequest(const MessagePtr& message);

  /**
   * @brief Used by the Application to respond (send Acknowledgment, Reset or
   * Non Confirmable message type) with a given message
   *
   * @throws FailedToDespatchMessage when internal socket could not send a
   * message within alloted time
   * @throws NotAResponse if a given message is not of
   * MessageType::NON_CONFIRMABLE,  MessageType::ACKNOWLEDGMENT or
   * MessageType::RESET type
   *
   * @param message
   */
  void respond(const MessagePtr& message);

  /**
   * @brief Used by the application to send a Non Confirmable message
   *
   * @throws FailedToDespatchMessage when internal socket could not send a
   * message within alloted time
   * @throws NotANotification if a given message is not of
   * MessageType::NON_CONFIRMABLE
   *
   * @param message
   */
  void notify(const MessagePtr& message);

  /**
   * @brief Return the assigned IP address of the internal socket
   *
   * @return std::string
   */
  std::string getAddress();

  /**
   * @brief Returns the assigned Port number of the internal socket
   *
   * @return std::size_t
   */
  std::size_t getPort();

  /**
   * @brief Implemented by the Application. This method is used by the
   * underlying socket implementation to dispatch incoming messages to the
   * application layer. Used when no ApplicationCallbackPtr has been provided
   * and CoAP::Socket is implemented via inheritance.
   *
   * @throws std::runtime_error if no implementation is available
   *
   * @param message
   */
  virtual void handleReceived(const MessagePtr& message);

private:
  using SocketInterfacePtr = std::unique_ptr<SocketServiceInterface>;

  SocketInterfacePtr socket_;
  ApplicationCallbackPtr application_cb_;
};

using SocketPtr = std::shared_ptr<Socket>;
/** @}*/
} // namespace CoAP
#endif //__COAP_SERVER_HPP