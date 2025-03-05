#include "Client.hpp"
#include "HaSLL/LoggerManager.hpp"
#include "MessageBuilder.hpp"

#include <thread>

using namespace std;
using namespace HaSLL;
using namespace CoAP_Example;

// NOLINTBEGIN(readability-magic-numbers)
Client::Client(const std::string& name, std::chrono::milliseconds handle_delay)
    : Client(name, makeStdUpstreamRequest(), makeStdUpstreamResponse(),
          handle_delay) {}

Client::Client(const std::string& name, const MessageObjectType& request,
    const MessageObjectType& response, std::chrono::milliseconds handle_delay)
    : Socket(false, 56583), request_type_(request), response_type_(response),
      printer_(make_unique<Printer>(name)), delay_(handle_delay),
      logger_(LoggerManager::registerTypedLogger(this)) {}

void Client::handleReceived(const MessagePtr& message) {
  if (delay_ > chrono::milliseconds(0)) {
    logger_->info("Sleeping for {} miliseconds", delay_.count());
    this_thread::sleep_for(delay_);
  }

  if (message) {
    logger_->info("Received a {} {} to {}:{} with ID {}",
        toString(message->getHeader()->getMessageType()),
        toString(message->getHeader()->getCodeType()), message->getAddressIP(),
        message->getAddressPort(), message->getHeader()->getMessageID());
    printer_->printMessage(message);
    if (message->getHeader()->getMessageType() != MessageType::Acknowledgment) {
      std::thread(
          [this](const MessagePtr& message) {
            auto response = writeResponse(message);
            if (response) {
              try {
                logger_->info("Sending Response to {}:{}",
                    response->getAddressIP(), response->getAddressPort());
                printer_->printMessage(response, false);
                respond(response);
                logger_->info("Response sent to {}:{}",
                    response->getAddressIP(), response->getAddressPort());
              } catch (const exception& ex) {
                logger_->critical(
                    "Caught an unhandled exception: {}", ex.what());
              }
            }
          },
          message)
          .detach();
    }
  } else {
    logger_->error("Received an empty message!");
  }
}

MessagePtr Client::writeResponse(const MessagePtr& message) {
  logger_->info("Generating a response to {}:{} with ID {}",
      message->getAddressIP(), message->getAddressPort(),
      message->getHeader()->getMessageID());

  if (message->getHeader()->getCodeType() == CodeType::Fetch) {
    // simulate long message processing
    this_thread::sleep_for(10ms);
  }

  auto builder = make_unique<MessageBuilder>(
      message->getAddressIP(), message->getAddressPort());
  builder->addToken(message->getToken());
  builder->addHeader(MessageType::Acknowledgment, response_type_.method_type,
      message->getHeader()->getMessageID());

  if (!response_type_.options.empty()) {
    builder->addOptions(response_type_.options);
  }

  if (response_type_.payload) {
    builder->addPayload(response_type_.payload);
  }

  return builder->getResult();
}

void Client::writeRequest(const std::string& address, std::size_t port) {
  MessagePtr request;
  try {
    auto builder = make_unique<MessageBuilder>(address, port);

    builder->addHeader(CoAP::MessageType::Confirmable,
        request_type_.method_type, Token::TokenSize::_8);

    if (!request_type_.options.empty()) {
      builder->addOptions(request_type_.options);
    }

    if (request_type_.payload) {
      builder->addPayload(request_type_.payload);
    }

    request = builder->getResult();
  } catch (const exception& ex) {
    string error_msg = "Could not build a CoAP Request for " + address + ":" +
        to_string(port) + " due to exception: " + ex.what();
    throw runtime_error(error_msg);
  }
  printer_->printMessage(request, false);
  auto response_future = this->request(request);

  auto response = response_future.get();
  if (response) {
    logger_->info("Received a {} {} to {}:{} with ID {}",
        toString(response->getHeader()->getMessageType()),
        toString(response->getHeader()->getCodeType()),
        response->getAddressIP(), response->getAddressPort(),
        response->getHeader()->getMessageID());
    printer_->printMessage(response);
  }
}

void Client::writeRequest(const MessagePtr& request) {
  logger_->info("Sending a {} {} to {}:{} with ID {}",
      toString(request->getHeader()->getMessageType()),
      toString(request->getHeader()->getCodeType()), request->getAddressIP(),
      request->getAddressPort(), request->getHeader()->getMessageID());
  printer_->printMessage(request, false);
  auto response_future = this->request(request);

  auto response = response_future.get();
  if (response) {
    logger_->info("Received a {} {} to {}:{} with ID {}",
        toString(response->getHeader()->getMessageType()),
        toString(response->getHeader()->getCodeType()),
        response->getAddressIP(), response->getAddressPort(),
        response->getHeader()->getMessageID());
    printer_->printMessage(response);
  }
}

void Client::writeNotification(const MessagePtr& notification) {
  logger_->info("Sending a {} {} to {}:{} with ID {}",
      toString(notification->getHeader()->getMessageType()),
      toString(notification->getHeader()->getCodeType()),
      notification->getAddressIP(), notification->getAddressPort(),
      notification->getHeader()->getMessageID());
  printer_->printMessage(notification, false);

  this->notify(notification);
}

string Client::getAddress() { return Socket::getAddress(); }

size_t Client::getPort() { return Socket::getPort(); }
// NOLINTEND(readability-magic-numbers)