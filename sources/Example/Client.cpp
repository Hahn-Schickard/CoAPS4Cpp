#include "Client.hpp"
#include "LoggerRepository.hpp"
#include "OptionBuilder.hpp"

using namespace std;
using namespace HaSLL;
using namespace CoAP_Example;

Client::Client(const std::string &name, std::chrono::milliseconds handle_delay)
    : Client(name, makeStdUpstreamRequest(), makeStdUpstreamResponse(),
             handle_delay) {}

Client::Client(const std::string &name, MessageObjectType request,
               MessageObjectType response,
               std::chrono::milliseconds handle_delay)
    : Socket("0.0.0.0", 56583), request_type_(request),
      response_type_(response), printer_(make_unique<Printer>(name)),
      delay_(handle_delay),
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
    logger_->log(SeverityLevel::INFO, "Received a {} {} to {}:{} Message {}",
                 toString(message->getHeader()->getMesageType()),
                 toString(message->getHeader()->getCodeType()),
                 message->getAddressIP(), message->getAddressPort(),
                 message->getHeader()->getMessageID());
    printer_->printMessage(message);
    auto response = writeResponse(message);
    if (response) {
      try {
        logger_->log(SeverityLevel::INFO, "Sending Response to {}:{}",
                     response->getAddressIP(), response->getAddressPort());
        respond(response);
        logger_->log(SeverityLevel::INFO, "Response sent to {}:{}",
                     response->getAddressIP(), response->getAddressPort());
      } catch (exception &ex) {
        logger_->log(SeverityLevel::CRITICAL,
                     "Caught an unhandled exception: {}", ex.what());
      }
    }
  } else {
    logger_->log(SeverityLevel::ERROR, "Received an empty message!");
  }
}

MessagePtr Client::writeResponse(MessagePtr message) {
  logger_->log(SeverityLevel::INFO, "Generating a response to {}:{} Message {}",
               message->getAddressIP(), message->getAddressPort(),
               message->getHeader()->getMessageID());

  if (message->getHeader()->getCodeType() == CodeType::FETCH) {
    // simulate long message processing
    this_thread::sleep_for(10ms);
  }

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

void Client::writeRequest(std::string address, std::size_t port) {
  auto request_header =
      make_shared<CoAP::Header>(CoAP::MessageType::CONFIRMABLE,
                                CoAP::TokenSize::_8, request_type_.method_type);
  auto request =
      make_shared<CoAP::Message>(address, port, move(request_header));
  request->generateToken();

  if (!request_type_.options.empty()) {
    *request += request_type_.options;
  }

  if (!request_type_.payload) {
    *request += request_type_.payload;
  }

  auto response_future = this->request(request);

  auto response = response_future.get();
  if (response) {
    logger_->log(SeverityLevel::INFO, "Received a {} {} to {}:{} Message {}",
                 toString(response->getHeader()->getMesageType()),
                 toString(response->getHeader()->getCodeType()),
                 response->getAddressIP(), response->getAddressPort(),
                 response->getHeader()->getMessageID());
    printer_->printMessage(response);
  }
}

void Client::writeRequest(MessagePtr request) {
  logger_->log(SeverityLevel::INFO, "Sending a {} {} to {}:{} Message {}",
               toString(request->getHeader()->getMesageType()),
               toString(request->getHeader()->getCodeType()),
               request->getAddressIP(), request->getAddressPort(),
               request->getHeader()->getMessageID());
  auto response_future = this->request(request);

  auto response = response_future.get();
  if (response) {
    logger_->log(SeverityLevel::INFO, "Received a {} {} to {}:{} Message {}",
                 toString(response->getHeader()->getMesageType()),
                 toString(response->getHeader()->getCodeType()),
                 response->getAddressIP(), response->getAddressPort(),
                 response->getHeader()->getMessageID());
    printer_->printMessage(response);
  }
}

string Client::getAddress() { return Socket::getAddress(); }

size_t Client::getPort() { return Socket::getPort(); }