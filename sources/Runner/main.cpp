#include "CoRE_Link.hpp"
#include "LoggerRepository.hpp"
#include "Server.hpp"
#include "SupportedContentFormats.hpp"

#include <chrono>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <thread>

using namespace HaSLL;
using namespace CoAP;
using namespace std;

void printHeader(shared_ptr<Header> header) {
  cout << " " << toString(header->getMesageType()) << " "
       << toString(header->getCodeType())
       << " with ID: " << header->getMessageID() << endl;
}

void printToken(vector<uint8_t> bytes) {
  uint8_t BYTE_MSB_MASK = 0xF0;
  uint8_t BYTE_LSB_MASK = 0xF;

  char const hex_chars[16] = {'0', '1', '2', '3', '4', '5', '6', '7',
                              '8', '9', 'A', 'B', 'C', 'D', 'F'};
  string hex;
  for (size_t i = 0; i < bytes.size(); i++) {
    hex += hex_chars[(bytes[i] & BYTE_MSB_MASK) >> 4];
    hex += hex_chars[(bytes[i] & BYTE_LSB_MASK)];
  }
  cout << " Token: " << hex << endl;
}

void printOption(shared_ptr<Option> option) {
  cout << "  " << toString(option->getOptionNumber()) << endl;
}

void printOptions(vector<shared_ptr<Option>> options) {
  cout << " Options list: " << endl;
  for (auto option : options) {
    printOption(option);
  }
}

void printBody(PayloadPtr body) {
  auto content_format = body->getContentFormat();
  cout << " Payload content format type: " << content_format->getAsString()
       << endl;
  switch (content_format->getIndex()) {
  case ContentFormatEncodings::CoRE_Link::index: {
    CoRE_Links payload = decode<CoRE_Links>(body);
    cout << " Payload contains: " << payload.toString() << endl;
    break;
  }
  default: {
    cout << "Decoder does not exist for " << content_format->getAsString()
         << " content format type" << endl;
  }
  }
}

void printMessage(shared_ptr<Message> message, shared_ptr<Logger> logger) {
  logger->log(SeverityLevel::INFO,
              "Processing inbox {} Message with id {} from {}:{}",
              toString(message->getHeader()->getCodeType()),
              message->getHeader()->getMessageID(), message->getAddressIP(),
              message->getAddressPort());
  cout << string(100, '=') << endl;
  cout << "Received a message from " << message->getAddressIP() << ":"
       << message->getAddressPort() << endl;
  printHeader(message->getHeader());
  printToken(message->getToken());
  printOptions(message->getOptions());
  printBody(message->getPayload());
}

shared_ptr<Message> writeResponse(shared_ptr<Message> message,
                                  shared_ptr<Logger> logger) {
  logger->log(SeverityLevel::INFO, "Generating a response to {}:{} Message {}",
              message->getAddressIP(), message->getAddressPort(),
              message->getHeader()->getMessageID());
  auto header = make_unique<Header>(
      MessageType::ACKNOWLEDGMENT, message->getToken().size(),
      CodeType::FORBIDDEN, message->getHeader()->getMessageID());
  auto response = make_shared<Message>(message->getAddressIP(),
                                       message->getAddressPort(), move(header));
  *response += message->getToken();
  return move(response);
}

void printSupportedContentFormat(
    tuple<bool, uint16_t, std::string> content_format) {
  if (get<0>(content_format) == true) {
    cout << " " << get<2>(content_format)
         << " content-format index: " << get<1>(content_format) << endl;
  } else {
    cout << " Invalid content format!" << endl;
  }
}

int main(int argc, const char *argv[]) {
  try {
    LoggerRepository::initialise("loggerConfig.json");
    auto logger =
        LoggerRepository::getInstance().registerLoger("Example_Runner");

    unique_ptr<Server> server;
    try {
      logger->log(SeverityLevel::INFO, "Instantiating CoAP Server!");
      server = make_unique<Server>();

      cout << "Supported CoAP Content formats: " << endl;
      printSupportedContentFormat(
          SupportedContentFormats::getSupportedContentFormat(0));
      printSupportedContentFormat(
          SupportedContentFormats::getSupportedContentFormat(
              ContentFormatEncodings::CoRE_Link::index));

      server->start();
      logger->log(SeverityLevel::INFO, "Started CoAP Server!");
      auto inbox = server->getInbox();
      if (argc > 1) {
        int sleep_period = atoi(argv[1]);
        this_thread::sleep_for(chrono::seconds(sleep_period));
      } else {
        for (;;) {
          if (auto incomming = inbox->front()) {
            printMessage(incomming, logger);
            if (auto response = writeResponse(incomming, logger)) {
              auto cleared = server->setOutgoingMessage(*response);
              cleared.get();
            }
            if (!inbox->pop(incomming)) {
              logger->log(SeverityLevel::ERROR,
                          "Failed to clean up a message with ID {} from {}:{}",
                          incomming->getHeader()->getMessageID(),
                          incomming->getAddressIP(),
                          incomming->getAddressPort());
            }
          }
        }
      }
    } catch (exception &e) {
      logger->log(SeverityLevel::ERROR, "Received an exception: {}", e.what());
      cerr << e.what();
    }
    if (server) {
      server->stop();
      logger->log(SeverityLevel::INFO, "CoAP Server was stopped!");
    }
    exit(EXIT_SUCCESS);
  } catch (const exception &ex) {
    cerr << ex.what();
    exit(EXIT_FAILURE);
  }
}