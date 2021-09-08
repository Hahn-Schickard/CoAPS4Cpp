#include "Server.hpp"
#include "LoggerRepository.hpp"
#include "OptionBuilder.hpp"

#include <thread>

using namespace std;
using namespace CoAP_Example;
using namespace HaSLL;

MessagePtr buildRequest(string addres, size_t port, MessageObjectType type) {
  auto header = make_unique<Header>(MessageType::CONFIRMABLE,
                                    CoAP::TokenSize::_8, type.method_type);
  auto request = make_shared<Message>(addres, port, move(header));
  request->generateToken();

  if (!type.options.empty()) {
    *request += type.options;
  }

  if (!type.payload) {
    *request += type.payload;
  }

  return move(request);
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
    logger_->log(SeverityLevel::INFO, "Received a {} {} to {}:{} Message {}",
                 toString(message->getHeader()->getMesageType()),
                 toString(message->getHeader()->getCodeType()),
                 message->getAddressIP(), message->getAddressPort(),
                 message->getHeader()->getMessageID());
    printer_->printMessage(message);
    auto request = buildRequest(message->getAddressIP(),
                                message->getAddressPort(), request_type_);
    writeRequest(request);
    writeCancelableRequest(message->getAddressIP(), message->getAddressPort());
    auto response = writeResponse(message);
    if (response) {
      try {
        logger_->log(SeverityLevel::INFO, "Sending Response to {}:{}",
                     response->getAddressIP(), response->getAddressPort());
        respond(response);
      } catch (exception &ex) {
        logger_->log(SeverityLevel::CRITICAL,
                     "Caught an unhandled exception: {}", ex.what());
      }
    }
  } else {
    logger_->log(SeverityLevel::ERROR, "Received an empty message!");
  }
}

void Server::writeRequest(MessagePtr request) {
  logger_->log(SeverityLevel::INFO, "Sending a {} {} to {}:{} Message {}",
               toString(request->getHeader()->getMesageType()),
               toString(request->getHeader()->getCodeType()),
               request->getAddressIP(), request->getAddressPort(),
               request->getHeader()->getMessageID());
  auto response_future = this->request(request);

  auto response = response_future.get();
  logger_->log(SeverityLevel::INFO, "Received a {} {} to {}:{} Message {}",
               toString(response->getHeader()->getMesageType()),
               toString(response->getHeader()->getCodeType()),
               response->getAddressIP(), response->getAddressPort(),
               response->getHeader()->getMessageID());
  printer_->printMessage(response);
}

void Server::writeCancelableRequest(std::string receiver_ip,
                                    unsigned int receiver_port) {
  auto request = buildRequest(receiver_ip, receiver_port,
                              makeCancelableDownstreamRequest());

  logger_->log(SeverityLevel::INFO, "Sending a {} {} to {}:{} Message {}",
               toString(request->getHeader()->getMesageType()),
               toString(request->getHeader()->getCodeType()),
               request->getAddressIP(), request->getAddressPort(),
               request->getHeader()->getMessageID());

  auto response_future = this->request(request);
  this_thread::sleep_for(10us);
  try {
    this->cancelRequest(request);
  } catch (exception &ex) {
    logger_->log(SeverityLevel::ERROR, "Failed to cancel a request: {}",
                 ex.what());
  }

  try {
    auto response = response_future.get();
  } catch (RequestCanceled &canceled) {
    logger_->log(SeverityLevel::INFO, "{} {} to {}:{} Message {} was canceled",
                 toString(request->getHeader()->getMesageType()),
                 toString(request->getHeader()->getCodeType()),
                 request->getAddressIP(), request->getAddressPort(),
                 request->getHeader()->getMessageID());
  } catch (exception &ex) {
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

  auto header = make_unique<Header>(
      MessageType::ACKNOWLEDGMENT, message->getTokensize(),
      response_type_.method_type, message->getHeader()->getMessageID());
  auto response = make_shared<Message>(message->getAddressIP(),
                                       message->getAddressPort(), move(header));
  *response += message->getToken();

  if (!response_type_.options.empty()) {
    *response += response_type_.options;
  }

  if (!response_type_.payload) {
    *response += response_type_.payload;
  }

  return move(response);
}

string Server::getAddress() { return Socket::getAddress(); }

size_t Server::getPort() { return Socket::getPort(); }