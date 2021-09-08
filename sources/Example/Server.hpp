#ifndef __COAP_APPLICATION_EXAMPLE_SERVER_HPP
#define __COAP_APPLICATION_EXAMPLE_SERVER_HPP

#include "Logger.hpp"
#include "MessageObjectType.hpp"
#include "Printer.hpp"
#include "Socket.hpp"

#include <chrono>

namespace CoAP_Example {
using namespace CoAP;

struct Server : public Socket {
  /**
   * @brief Creates a CoAP::Server with request set to makeStdUpstreamRequest()
   * and response set to makeStdUpstreamResponse()
   *
   * @param name
   * @param handle_delay
   */
  Server(const std::string &name,
         std::chrono::milliseconds handle_delay = std::chrono::milliseconds(0));

  /**
   * @brief Creates a CoAP::Server with given request and response types
   *
   * @param name
   * @param request
   * @param response
   * @param handle_delay
   */
  Server(const std::string &name, MessageObjectType request,
         MessageObjectType response,
         std::chrono::milliseconds handle_delay = std::chrono::milliseconds(0));
  ~Server();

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

private:
  /**
   * @brief Writes a given message. This is only used internally after
   * handleReceived() was called
   *
   * @param message
   */
  void writeRequest(MessagePtr message);

  /**
   * @brief Writes a dummy request to a given receiver and then cancels it
   *
   * @param receiver_ip
   * @param receiver_port
   */
  void writeCancelableRequest(std::string receiver_ip,
                              unsigned int receiver_port);

  /**
   * @see CoAP::Socket::handleReceived(MessagePtr)
   *
   * @param message
   */
  void handleReceived(MessagePtr message) override;

  /**
   * @brief Writes the default response to a given message. Response type is set
   * by MessageObjectType by constructor
   *
   * @param message
   * @return MessagePtr
   */
  MessagePtr writeResponse(MessagePtr message);

  MessageObjectType request_type_;
  MessageObjectType response_type_;
  std::unique_ptr<Printer> printer_;
  std::chrono::milliseconds delay_;
  std::shared_ptr<HaSLL::Logger> logger_;
};

}; // namespace CoAP_Example

#endif //__COAP_APPLICATION_EXAMPLE_SERVER_HPP