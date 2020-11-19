#ifndef __COAP_SERVER_HPP
#define __COAP_SERVER_HPP

#include "CoAP_Message.hpp"
#include "Threadsafe_HashSet.hpp"

#include <memory>
#include <string>

namespace CoAP {

using SharedMessageBuffer = std::shared_ptr<ThreadsafeHashSet<CoAP::Message>>;

class SocketInterface {
public:
  virtual ~SocketInterface() = default;

  virtual void start() = 0;
  virtual void stop() = 0;
};

class Server {
  SharedMessageBuffer incoming_messages_, outgoing_messages_;
  std::unique_ptr<SocketInterface> socket_;

public:
  Server();
  Server(const std::string &ip_address, unsigned int port_id);
  Server(bool ip_v6_handler, unsigned int port_id);

  void start();
  void stop();

  SharedMessageBuffer getIncomingMessages();
  SharedMessageBuffer getOutgoingMessages();
};
} // namespace CoAP

#endif //__COAP_SERVER_HPP