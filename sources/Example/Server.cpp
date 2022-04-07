#include "Server.hpp"
#include "LoggerRepository.hpp"
#include "MessageBuilder.hpp"

#include <thread>

using namespace std;
using namespace CoAP_Example;
using namespace HaSLL;

MessagePtr buildRequest(string address, size_t port, MessageObjectType type) {
  auto builder = make_unique<MessageBuilder>(address, port);

  builder->addHeader(MessageType::CONFIRMABLE, type.method_type,
                     Token::TokenSize::_8);

  if (!type.options.empty()) {
    builder->addOptions(type.options);
  }

  if (type.payload) {
    builder->addPayload(type.payload);
  }

  return builder->getResult();
}

Server::Server(const string &name, chrono::milliseconds handle_delay)
    : Server(name, makeStdDownstreamRequest(), makeStdDownstreamResponse(),
             handle_delay) {}

Server::Server(const string &name, MessageObjectType request,
               MessageObjectType response, chrono::milliseconds handle_delay)
    : Socket("0.0.0.0", 5683), request_type_(request), response_type_(response),
      printer_(make_unique<Printer>(name)), delay_(handle_delay),
      logger_(LoggerRepository::getInstance().registerTypedLoger(this)) {}

Server::~Server() {
  LoggerRepository::getInstance().deregisterLoger(logger_->getName());
}

void Server::handleReceived(MessagePtr message) {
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
    if (message->getHeader()->getMesageType() == MessageType::CONFIRMABLE) {
      auto request = buildRequest(message->getAddressIP(),
                                  message->getAddressPort(), request_type_);
      writeRequest(request);
      writeCancelableRequest(message->getAddressIP(),
                             message->getAddressPort());
      auto response = writeResponse(message);
      if (response) {
        try {
          logger_->log(SeverityLevel::INFO, "Sending Response to {}:{}",
                       response->getAddressIP(), response->getAddressPort());
          printer_->printMessage(response, false);
          respond(response);
        } catch (const exception &ex) {
          logger_->log(SeverityLevel::CRITICAL,
                       "Caught an unhandled exception: {}", ex.what());
        }
      }
    }
  } else {
    logger_->log(SeverityLevel::ERROR, "Received an empty message!");
  }
}

void Server::writeRequest(MessagePtr request) {
  if (request) {
    logger_->log(SeverityLevel::INFO, "Sending a {} {} to {}:{} with ID {}",
                 toString(request->getHeader()->getMesageType()),
                 toString(request->getHeader()->getCodeType()),
                 request->getAddressIP(), request->getAddressPort(),
                 request->getHeader()->getMessageID());
    printer_->printMessage(request, false);
    auto response_future = this->request(request);

    auto response = response_future.get();
    logger_->log(SeverityLevel::INFO, "Received a {} {} to {}:{} with ID {}",
                 toString(response->getHeader()->getMesageType()),
                 toString(response->getHeader()->getCodeType()),
                 response->getAddressIP(), response->getAddressPort(),
                 response->getHeader()->getMessageID());
    printer_->printMessage(response);
  } else {
    throw runtime_error("Can not dispatch an empty request!");
  }
}

void Server::writeCancelableRequest(std::string receiver_ip,
                                    unsigned int receiver_port) {
  auto request = buildRequest(receiver_ip, receiver_port,
                              makeCancelableDownstreamRequest());

  logger_->log(
      SeverityLevel::INFO, "Sending a cancelable {} {} to {}:{} with ID {}",
      toString(request->getHeader()->getMesageType()),
      toString(request->getHeader()->getCodeType()), request->getAddressIP(),
      request->getAddressPort(), request->getHeader()->getMessageID());
  printer_->printMessage(request, false);

  auto response_future = this->request(request);
  this_thread::sleep_for(10us);
  try {
    logger_->log(SeverityLevel::TRACE, "Canceling {} {} for {}:{} with id {} ",
                 toString(request->getHeader()->getMesageType()),
                 toString(request->getHeader()->getCodeType()),
                 request->getAddressIP(), request->getAddressPort(),
                 request->getHeader()->getMessageID());
    this->cancelRequest(request);
  } catch (const exception &ex) {
    logger_->log(SeverityLevel::ERROR, "Failed to cancel a request: {}",
                 ex.what());
  }

  try {
    auto response = response_future.get();
    printer_->printMessage(response);
  } catch (RequestCanceled &canceled) {
    logger_->log(SeverityLevel::INFO, "{} {} to {}:{} Message {} was canceled",
                 toString(request->getHeader()->getMesageType()),
                 toString(request->getHeader()->getCodeType()),
                 request->getAddressIP(), request->getAddressPort(),
                 request->getHeader()->getMessageID());
  } catch (const exception &ex) {
    logger_->log(SeverityLevel::ERROR,
                 "Encountered an error while handling {} {} response from "
                 "{}:{}. Exception: {}",
                 toString(request->getHeader()->getMesageType()),
                 toString(request->getHeader()->getCodeType()),
                 request->getAddressIP(), request->getAddressPort(), ex.what());
  }
}

MessagePtr Server::writeResponse(MessagePtr message) {
  logger_->log(SeverityLevel::INFO, "Generating a response to {}:{} Message {}",
               message->getAddressIP(), message->getAddressPort(),
               message->getHeader()->getMessageID());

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

string Server::getAddress() { return Socket::getAddress(); }

size_t Server::getPort() { return Socket::getPort(); }