#ifndef __COAP_APPLICATION_EXAMPLE_CLIENT_HPP
#define __COAP_APPLICATION_EXAMPLE_CLIENT_HPP

#include "HaSLL/Logger.hpp"
#include "MessageObjectType.hpp"
#include "Printer.hpp"
#include "Socket.hpp"

#include <chrono>

namespace CoAP_Example {
using namespace CoAP;
struct Client : public Socket {

  /**
   * @brief Creates a CoAP::Client with request set to makeStdUpstreamRequest()
   * and response set to makeStdUpstreamResponse()
   *
   * @param name
   * @param handle_delay
   */
  Client(const std::string& name,
      std::chrono::milliseconds handle_delay = std::chrono::milliseconds(0));

  /**
   * @brief Creates a CoAP::Client with given request and response types
   *
   * @param name
   * @param request
   * @param response
   * @param handle_delay
   */
  Client(const std::string& name, const MessageObjectType& request,
      const MessageObjectType& response,
      std::chrono::milliseconds handle_delay = std::chrono::milliseconds(0));

  /**
   * @see CoAP::Socket::getAddress()
   *
   * @return std::string
   */
  std::string getAddress();

  /**
   * @see CoAP::Socket::getPort()
   *
   * @return std::size_t
   */
  std::size_t getPort();

  /**
   * @brief Write the default request to a given socket. Request type is set
   * by MessageObjectType by constructor
   *
   * @param address
   * @param port
   */
  void writeRequest(const std::string& address, std::size_t port);

  /**
   * @brief Writes a given message
   *
   * @param message
   */
  void writeRequest(const MessagePtr& request);

  /**
   * @brief Writes a non confirmable notification
   *
   * @param message
   */
  void writeNotification(const MessagePtr& notification);

private:
  /**
   * @see CoAP::Socket::handleReceived(MessagePtr)
   *
   * @param message
   */
  void handleReceived(const MessagePtr& message) override;

  /**
   * @brief Writes the default response to a given message. Response type is set
   * by MessageObjectType by constructor
   *
   * @param message
   * @return MessagePtr
   */
  MessagePtr writeResponse(const MessagePtr& message);

  MessageObjectType request_type_;
  MessageObjectType response_type_;
  std::unique_ptr<Printer> printer_;
  std::chrono::milliseconds delay_;
  HaSLL::LoggerPtr logger_;
};
} // namespace CoAP_Example

#endif //__COAP_APPLICATION_EXAMPLE_CLIENT_HPP