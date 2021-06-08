#include "CoRE_Link.hpp"
#include "LoggerRepository.hpp"
#include "OptionBuilder.hpp"
#include "Socket.hpp"
#include "SupportedContentFormats.hpp"

#include "Accept.hpp"

#include <chrono>
#include <cstdlib>
#include <iostream>
#include <memory>
#include <thread>

using namespace HaSLL;
using namespace CoAP;
using namespace std;

struct Application : Socket {
  Application()
      : logger_(LoggerRepository::getInstance().registerTypedLoger(this)) {}

private:
  shared_ptr<Logger> logger_;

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

  void printOptions(Options options) {
    cout << " Options list: " << endl;
    for (auto option_it : options) {
      printOption(option_it.second);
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

  MessagePtr writeResponse(MessagePtr message) {
    logger_->log(SeverityLevel::INFO,
                 "Generating a response to {}:{} Message {}",
                 message->getAddressIP(), message->getAddressPort(),
                 message->getHeader()->getMessageID());

    auto header = make_unique<Header>(
        MessageType::ACKNOWLEDGMENT, message->getTokensize(),
        CodeType::FORBIDDEN, message->getHeader()->getMessageID());
    auto response = make_shared<Message>(
        message->getAddressIP(), message->getAddressPort(), move(header));
    *response += message->getToken();

    return move(response);
  }

  void printMessage(MessagePtr message) {
    logger_->log(SeverityLevel::INFO,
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

  void discover(MessagePtr message) {
    cout << string(100, '~') << endl;
    auto payload = message->getPayload();
    auto content_format = payload->getContentFormat();
    if (content_format->getIndex() ==
        ContentFormatEncodings::CoRE_Link::index) {
      CoRE_Links object_instances = decode<CoRE_Links>(payload);

      for (auto object_instance : object_instances.getLinks()) {
        if (object_instance.getTarget() != string()) {
          Options options;
          auto target = object_instance.splitTarget('/');
          for (auto path_part : target) {
            options += build(OptionNumber::URI_PATH, path_part);
          }
          auto content_format_index = ContentFormatEncodings::CoRE_Link::index;
          options += build(OptionNumber::ACCEPT, content_format_index);

          auto header = make_shared<Header>(MessageType::CONFIRMABLE,
                                            TokenSize::_8, CodeType::GET);
          auto discover = make_shared<Message>(
              message->getAddressIP(), message->getAddressPort(), move(header));
          *discover += options;

          cout << "Sending Discover request" << endl;
          auto response_future = request(discover);

          auto response = response_future.get();
          cout << "Discover response: " << endl;
          printMessage(response);
        }
      }
    }
  }

  void handleReceived(MessagePtr message) final {
    if (message) {
      printMessage(message);
      discover(message);
      auto response = writeResponse(message);
      if (response) {
        try {
          cout << string(100, '=') << endl;
          cout << "Sending Response to " << response->getAddressIP() << " "
               << response->getAddressPort() << endl;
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
};

int main(int argc, const char *argv[]) {
  try {
    LoggerRepository::initialise("loggerConfig.json");
    auto logger =
        LoggerRepository::getInstance().registerLoger("Example_Runner");

    unique_ptr<Application> app;
    try {
      logger->log(SeverityLevel::INFO, "Instantiating CoAP Socket!");
      app = make_unique<Application>();

      app->start();
      logger->log(SeverityLevel::INFO, "Started CoAP Socket!");
      if (argc > 1) {
        int sleep_period = atoi(argv[1]);
        this_thread::sleep_for(chrono::seconds(sleep_period));
      } else {
        for (;;) {
        }
      }
    } catch (exception &e) {
      logger->log(SeverityLevel::ERROR, "Received an exception: {}", e.what());
      cerr << e.what();
    }
    if (app) {
      app->stop();
      logger->log(SeverityLevel::INFO, "CoAP Socket was stopped!");
    }
    exit(EXIT_SUCCESS);
  } catch (const exception &ex) {
    cerr << ex.what();
    exit(EXIT_FAILURE);
  }
}