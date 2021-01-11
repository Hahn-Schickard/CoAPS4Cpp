#include "Server.hpp"
#include "Header.hpp"
#include "LoggerRepository.hpp"
#include "Message.hpp"
#include "Option.hpp"
#include "OptionBuilder.hpp"
#include "Payload.hpp"
#include "SupportedContentFormats.hpp"

#include <array>
#include <asio.hpp>
#include <memory>
#include <string>
#include <vector>

#define PACKET_SIZE_UPPER_BOUND 65536
#define HEADER_SIZE 4
#define PAYLOAD_MARKER_SIZE 1

using namespace std;
using namespace HaSLL;
using namespace asio;
using asio::ip::udp;

namespace CoAP {

udp selectProtocol(bool ip_v6) {
  if (ip_v6) {
    return asio::ip::udp::v6();
  } else {
    return asio::ip::udp::v4();
  }
}

vector<uint8_t> extractSubvector(vector<uint8_t> &parent, size_t end_index,
                                 size_t start_index = 0) {
  vector<uint8_t> result;
  if (!parent.empty()) {
    result = vector<uint8_t>(parent.begin() + start_index,
                             parent.begin() + end_index);
    parent.erase(parent.begin() + start_index, parent.begin() + end_index);
  }
  return result;
}

vector<uint8_t> processToken(vector<uint8_t> &udp_datagram,
                             uint8_t token_lenght) {
  if (!udp_datagram.empty()) {
    if (token_lenght > 0) {
      return extractSubvector(udp_datagram, token_lenght);
    }
  }
}

Options processOptions(vector<uint8_t> &udp_datagram) {
  Options options;
  if (!udp_datagram.empty()) {
    deque<uint8_t> payload(udp_datagram.begin(), udp_datagram.end());

    auto previous = OptionPtr();
    OptionPtr current;
    do {
      try {
        current = build(previous, payload);
        options.push_back(current);
        previous = current;
      } catch (PayloadMarkerDetected &exp) {
        payload.erase(payload.begin(), payload.begin() + PAYLOAD_MARKER_SIZE);
        break;
      }
    } while (!payload.empty());
    udp_datagram = vector<uint8_t>(payload.begin(), payload.end());
  }
  return options;
}

PayloadPtr processPayload(vector<uint8_t> &udp_datagram, Options options) {
  if (!udp_datagram.empty()) {
    shared_ptr<ContentFormat> content_format;
    for (auto &option : options) {
      if (option->getOptionNumber() == OptionNumber::CONTENT_FORMAT) {
        content_format = static_pointer_cast<ContentFormat>(option);
        return make_shared<Payload>(content_format->getIndex(), udp_datagram);
      }
    }
  }
  return PayloadPtr();
}

struct SocketService {
  SocketService(shared_ptr<udp::socket> socket, InboxPtr incoming_messages,
                OutboxPtr outgoing_messages)
      : socket_(socket), incoming_messages_(incoming_messages),
        outgoing_messages_(outgoing_messages), incoming_datagram_{},
        outgoing_datagram_{},
        logger_(LoggerRepository::getInstance().registerTypedLoger(this)) {
    logger_->log(SeverityLevel::INFO, "Opening a {} port on {}",
                 socket_->local_endpoint().port(),
                 socket_->local_endpoint().address().to_string());
    trySend(); // Queue up initial async operation so io_context has
               // something to run
  }

  ~SocketService() {
    LoggerRepository::getInstance().deregisterLoger(logger_->getName());
  }

private:
  void tryReceive() {
    socket_->async_receive_from(
        asio::buffer(incoming_datagram_), sender_endpoint_,
        [this](error_code error, size_t bytes_received) {
          if (error) {
            logger_->log(SeverityLevel::ERROR,
                         "Received an error while trying to receive a message. "
                         "Error Code {}:{}",
                         error.value(), error.message());
            bytes_received =
                0; // make sure it is 0, so nothing is read on an error
          }
          if (bytes_received == 0) {
            trySend();
          } else {
            handleIncommingMessage(bytes_received);
          }
        });
  }

  void trySend() {
    if (auto message = outgoing_messages_->front()) {
      // create a weak_ptr to track if message was already cleand up
      weak_ptr<Message> message_tracker(message);
      try {
        logger_->log(SeverityLevel::TRACE,
                     "Prepearing to send a {} Message with ID {} to {}:{}",
                     toString(message->getHeader()->getCodeType()),
                     message->getHeader()->getMessageID(),
                     sender_endpoint_.address().to_string(),
                     sender_endpoint_.port());
        outgoing_datagram_ = message->toPacket();
        socket_->async_send_to(
            asio::buffer(outgoing_datagram_),
            udp::endpoint(
                asio::ip::address::from_string(message->getAddressIP()),
                message->getAddressPort()),
            // pass the message tracker to lambda, so it can use the shared_ptr
            // without a memory leak. WriteHanler's bytes_sent argument is not
            // used, since async_send_to() only calls the handler when the whole
            // buffer is sent
            [message_tracker, this](error_code error, size_t /*bytes_sent*/) {
              if (error) {
                logger_->log(SeverityLevel::ERROR,
                             "Received an error while sending a message. Error "
                             "Code {}:{}",
                             error.value(), error.message());
              }
              // check if message was not cleaned up
              if (auto message = message_tracker.lock()) {
                // remove the message from the queue
                if (outgoing_messages_->pop(message)) {
                  logger_->log(SeverityLevel::TRACE,
                               "{} Message with ID {} was sent to {}:{}",
                               toString(message->getHeader()->getCodeType()),
                               message->getHeader()->getMessageID(),
                               sender_endpoint_.address().to_string(),
                               sender_endpoint_.port());
                } else {
                  logger_->log(SeverityLevel::TRACE,
                               "{} Message with ID {} for {}:{} was already "
                               "removed from the outbox.",
                               toString(message->getHeader()->getCodeType()),
                               message->getHeader()->getMessageID(),
                               sender_endpoint_.address().to_string(),
                               sender_endpoint_.port());
                }
              } else {
                logger_->log(
                    SeverityLevel::ERROR,
                    "Tried to clean up a Message that is no longer valid.");
              }
              outgoing_datagram_.clear();
            });
      } catch (bad_alloc &ex) {
        logger_->log(SeverityLevel::ERROR,
                     "Could not serialise message with ID {} for {}:{}, {}",
                     message->getHeader()->getMessageID(),
                     message->getAddressIP(), message->getAddressPort(),
                     ex.what());
      } catch (exception &ex) {
        logger_->log(SeverityLevel::CRITICAL,
                     "Received an unhandled exception while sending a message. "
                     "Exception: {}",
                     ex.what());
      }
    }
    tryReceive();
  }

  void handleIncommingMessage(size_t bytes_received) {
    try {
      logger_->log(SeverityLevel::TRACE, "Processing a message from {}:{}",
                   sender_endpoint_.address().to_string(),
                   sender_endpoint_.port());
      // copy incomming bytes into local buffer
      vector<uint8_t> udp_datagram(incoming_datagram_.begin(),
                                   incoming_datagram_.begin() + bytes_received);

      auto header_datagram = extractSubvector(udp_datagram, HEADER_SIZE);
      auto message = make_shared<Message>(
          sender_endpoint_.address().to_string(), sender_endpoint_.port(),
          fromPacket(header_datagram));

      if (!incoming_messages_->exists(message)) {
        *message +=
            processToken(udp_datagram, message->getHeader()->getTokenLenght());
        *message += processOptions(udp_datagram);
        *message += processPayload(udp_datagram, message->getOptions());

        if (incoming_messages_->push(message)) {
          logger_->log(SeverityLevel::TRACE,
                       "Adding {} Message with ID {} from {}:{} to the inbox.",
                       toString(message->getHeader()->getCodeType()),
                       message->getHeader()->getMessageID(),
                       sender_endpoint_.address().to_string(),
                       sender_endpoint_.port());
        } else {
          logger_->log(SeverityLevel::TRACE,
                       "Received a duplicate {} Message with ID {} from {}:{}",
                       toString(message->getHeader()->getCodeType()),
                       message->getHeader()->getMessageID(),
                       sender_endpoint_.address().to_string(),
                       sender_endpoint_.port());
        }
      }
    } catch (bad_alloc &ex) {
      logger_->log(SeverityLevel::ERROR,
                   "Failled to copy incomming datagram into local buffer: {}",
                   ex.what());
    } catch (domain_error &ex) {
      logger_->log(
          SeverityLevel::ERROR,
          "Received a domain error when processing datagram from {}:{}. {}",
          sender_endpoint_.address().to_string(), sender_endpoint_.port(),
          ex.what());
    } catch (exception &ex) {
      logger_->log(SeverityLevel::CRITICAL,
                   "Received an unhandled exception while sending a message. "
                   "Exception: {}",
                   ex.what());
    }
    trySend();
  }

  shared_ptr<udp::socket> socket_;
  InboxPtr incoming_messages_;
  OutboxPtr outgoing_messages_;
  array<uint8_t, PACKET_SIZE_UPPER_BOUND> incoming_datagram_;
  vector<uint8_t> outgoing_datagram_;
  udp::endpoint sender_endpoint_;
  shared_ptr<Logger> logger_;
};

class SocketServiceRunner : public SocketInterface {
  io_context io_context_;
  shared_ptr<udp::socket> socket_;
  unique_ptr<SocketService> service_;
  unique_ptr<std::thread> task_runner_thread_;

public:
  SocketServiceRunner(InboxPtr incominng_messages, OutboxPtr outgoing_messages)
      : SocketServiceRunner(udp::endpoint(udp::v4(), 5683), incominng_messages,
                            outgoing_messages) {}

  SocketServiceRunner(udp::endpoint socket_endpoint,
                      InboxPtr incominng_messages, OutboxPtr outgoing_messages)
      : io_context_(),
        socket_(make_shared<udp::socket>(io_context_, socket_endpoint)),
        service_(make_unique<SocketService>(socket_, incominng_messages,
                                            outgoing_messages)) {}

  SocketServiceRunner(const string &address, unsigned int port_id,
                      InboxPtr incominng_messages, OutboxPtr outgoing_messages)
      : SocketServiceRunner(udp::endpoint(ip::make_address(address), port_id),
                            incominng_messages, outgoing_messages) {}

  SocketServiceRunner(bool ip_v6_handler, unsigned int port_id,
                      InboxPtr incominng_messages, OutboxPtr outgoing_messages)
      : SocketServiceRunner(
            udp::endpoint(selectProtocol(ip_v6_handler), port_id),
            incominng_messages, outgoing_messages) {}

  void start() override {
    task_runner_thread_ = make_unique<std::thread>([this]() {
      // run() method can throw an exception, let it propogate to application
      // layer
      io_context_.run();
    });
  }

  void stop() override {
    io_context_.stop();
    socket_->cancel();
    task_runner_thread_->join();
    socket_->close();
  }
};

Server::Server()
    : socket_(make_unique<SocketServiceRunner>(inbox_, outbox_)),
      logger_(LoggerRepository::getInstance().registerTypedLoger(this)) {
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::PlainText>();
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::CoRE_Link>();
}

Server::Server(const string &ip_address, unsigned int port_id)
    : socket_(make_unique<SocketServiceRunner>(ip_address, port_id, inbox_,
                                               outbox_)),
      logger_(LoggerRepository::getInstance().registerTypedLoger(this)) {}

Server::Server(bool is_IPv6_socket, unsigned int port_id)
    : socket_(make_unique<SocketServiceRunner>(is_IPv6_socket, port_id, inbox_,
                                               outbox_)),
      logger_(LoggerRepository::getInstance().registerTypedLoger(this)){};

void Server::start() { socket_->start(); }

void Server::stop() { socket_->stop(); }

InboxPtr Server::getInbox() { return inbox_; }

future<void> Server::setOutgoingMessage(const Message &message) {
  return outbox_->push(message);
}
} // namespace CoAP