#include "Client.hpp"
#include "LoggerRepository.hpp"
#include "MessageBuilder.hpp"

#include <thread>

using namespace std;
using namespace HaSLL;
using namespace CoAP_Example;

Client::Client(const std::string &name, std::chrono::milliseconds handle_delay)
    : Client(name, makeStdUpstreamRequest(), makeStdUpstreamResponse(),
             handle_delay) {}

Client::Client(const std::string &name, MessageObjectType request,
               MessageObjectType response,
               std::chrono::milliseconds handle_delay)
    : Socket(false, 56583), request_type_(request), response_type_(response),
      printer_(make_unique<Printer>(name)), delay_(handle_delay),
      logger_(LoggerRepository::getInstance().registerTypedLoger(this)) {}

Client::~Client() {
  LoggerRepository::getInstance().deregisterLoger(logger_->getName());
}

void Client::handleReceived(MessagePtr message) {
  if (delay_ > chrono::milliseconds(0)) {
    logger_->log(SeverityLevel::INFO, "Sleeping for {} miliseconds",
                 delay_.count());
    this_thread::sleep_for(delay_);
  }

  if (message) {
    logger_->log(SeverityLevel::INFO, "Received a {} {} to {}:{} with ID {}",
                 toString(message->getHeader()->getMesageType()),
                 toString(message->getHeader()->getCodeType()),
                 message->getAddressIP(), message->getAddressPort(),
                 message->getHeader()->getMessageID());
    printer_->printMessage(message);
    if (message->getHeader()->getMesageType() != MessageType::ACKNOWLEDGMENT) {
      std::thread(
          [this](MessagePtr message) {
            auto response = writeResponse(message);
            if (response) {
              try {
                logger_->log(SeverityLevel::INFO, "Sending Response to {}:{}",
                             response->getAddressIP(),
                             response->getAddressPort());
                printer_->printMessage(response, false);
                respond(response);
                logger_->log(SeverityLevel::INFO, "Response sent to {}:{}",
                             response->getAddressIP(),
                             response->getAddressPort());
              } catch (const exception &ex) {
                logger_->log(SeverityLevel::CRITICAL,
                             "Caught an unhandled exception: {}", ex.what());
              }
            }
          },
          message)
          .detach();
    }
  } else {
    logger_->log(SeverityLevel::ERROR, "Received an empty message!");
  }
}

MessagePtr Client::writeResponse(MessagePtr message) {
  logger_->log(SeverityLevel::INFO, "Generating a response to {}:{} with ID {}",
               message->getAddressIP(), message->getAddressPort(),
               message->getHeader()->getMessageID());

  if (message->getHeader()->getCodeType() == CodeType::FETCH) {
    // simulate long message processing
    this_thread::sleep_for(10ms);
  }

  auto builder = make_unique<MessageBuilder>(message->getAddressIP(),
                                             message->getAddressPort());
  builder->addToken(message->getToken());
  builder->addHeader(MessageType::ACKNOWLEDGMENT, response_type_.method_type,
                     message->getHeader()->getMessageID());

  if (!response_type_.options.empty()) {
    builder->addOptions(response_type_.options);
  }

  if (response_type_.payload) {
    builder->addPayload(response_type_.payload);
  }

  return builder->getResult();
}

void Client::writeRequest(std::string address, std::size_t port) {
  MessagePtr request;
  try {
    auto builder = make_unique<MessageBuilder>(address, port);

    builder->addHeader(CoAP::MessageType::CONFIRMABLE,
                       request_type_.method_type, Token::TokenSize::_8);

    if (!request_type_.options.empty()) {
      builder->addOptions(request_type_.options);
    }

    if (request_type_.payload) {
      builder->addPayload(request_type_.payload);
    }

    request = builder->getResult();
  } catch (const exception &ex) {
    string error_msg = "Could not build a CoAP Request for " + address + ":" +
                       to_string(port) + " due to exception: " + ex.what();
    throw runtime_error(error_msg);
  }
  printer_->printMessage(request, false);
  auto response_future = this->request(request);

  auto response = response_future.get();
  if (response) {
    logger_->log(SeverityLevel::INFO, "Received a {} {} to {}:{} with ID {}",
                 toString(response->getHeader()->getMesageType()),
                 toString(response->getHeader()->getCodeType()),
                 response->getAddressIP(), response->getAddressPort(),
                 response->getHeader()->getMessageID());
    printer_->printMessage(response);
  }
}

void Client::writeRequest(MessagePtr request) {
  logger_->log(SeverityLevel::INFO, "Sending a {} {} to {}:{} with ID {}",
               toString(request->getHeader()->getMesageType()),
               toString(request->getHeader()->getCodeType()),
               request->getAddressIP(), request->getAddressPort(),
               request->getHeader()->getMessageID());
  printer_->printMessage(request, false);
  auto response_future = this->request(request);

  auto response = response_future.get();
  if (response) {
    logger_->log(SeverityLevel::INFO, "Received a {} {} to {}:{} with ID {}",
                 toString(response->getHeader()->getMesageType()),
                 toString(response->getHeader()->getCodeType()),
                 response->getAddressIP(), response->getAddressPort(),
                 response->getHeader()->getMessageID());
    printer_->printMessage(response);
  }
}

void Client::writeNotification(MessagePtr notification) {
  logger_->log(SeverityLevel::INFO, "Sending a {} {} to {}:{} with ID {}",
               toString(notification->getHeader()->getMesageType()),
               toString(notification->getHeader()->getCodeType()),
               notification->getAddressIP(), notification->getAddressPort(),
               notification->getHeader()->getMessageID());
  printer_->printMessage(notification, false);

  this->notify(notification);
}

string Client::getAddress() { return Socket::getAddress(); }

size_t Client::getPort() { return Socket::getPort(); }