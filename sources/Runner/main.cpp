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

void printMessage(shared_ptr<Message> message, shared_ptr<Logger> logger) {
  auto timer_start = std::chrono::high_resolution_clock::now();
  logger->log(SeverityLevel::INFO,
              "Processing inbox {} Message with id {} from {}:{}",
              toString(message->getHeader()->getCodeType()),
              message->getHeader()->getMessageID(), message->getAddressIP(),
              message->getAddressPort());
  cout << string(100, '=') << endl;
  cout << "Received a message from " << message->getAddressIP() << ":"
       << message->getAddressPort() << endl;
  auto timer_end = std::chrono::high_resolution_clock::now();
  logger->log(SeverityLevel::DEBUG, "printMessage::meta_print_duration: {} us",
              std::chrono::duration_cast<std::chrono::microseconds>(timer_end -
                                                                    timer_start)
                  .count());

  timer_start = std::chrono::high_resolution_clock::now();
  printHeader(message->getHeader());
  timer_end = std::chrono::high_resolution_clock::now();
  logger->log(SeverityLevel::DEBUG,
              "printMessage::header_print_duration: {} us",
              std::chrono::duration_cast<std::chrono::microseconds>(timer_end -
                                                                    timer_start)
                  .count());

  timer_start = std::chrono::high_resolution_clock::now();
  printToken(message->getToken());
  timer_end = std::chrono::high_resolution_clock::now();
  logger->log(SeverityLevel::DEBUG, "printMessage::token_print_duration: {} us",
              std::chrono::duration_cast<std::chrono::microseconds>(timer_end -
                                                                    timer_start)
                  .count());

  timer_start = std::chrono::high_resolution_clock::now();
  printOptions(message->getOptions());
  timer_end = std::chrono::high_resolution_clock::now();
  logger->log(SeverityLevel::DEBUG,
              "printMessage::options_print_duration: {} us",
              std::chrono::duration_cast<std::chrono::microseconds>(timer_end -
                                                                    timer_start)
                  .count());

  timer_start = std::chrono::high_resolution_clock::now();
  printBody(message->getPayload());
  timer_end = std::chrono::high_resolution_clock::now();
  logger->log(SeverityLevel::DEBUG,
              "printMessage::payload_print_duration: {} us",
              std::chrono::duration_cast<std::chrono::microseconds>(timer_end -
                                                                    timer_start)
                  .count());
}

shared_ptr<Message> writeResponse(shared_ptr<Message> message,
                                  shared_ptr<Logger> logger) {
  auto timer_start = std::chrono::high_resolution_clock::now();
  logger->log(SeverityLevel::INFO, "Generating a response to {}:{} Message {}",
              message->getAddressIP(), message->getAddressPort(),
              message->getHeader()->getMessageID());
  auto timer_end = std::chrono::high_resolution_clock::now();
  logger->log(SeverityLevel::DEBUG, "writeResponse::logging_duration: {} us",
              std::chrono::duration_cast<std::chrono::microseconds>(timer_end -
                                                                    timer_start)
                  .count());

  timer_start = std::chrono::high_resolution_clock::now();
  auto header = make_unique<Header>(
      MessageType::ACKNOWLEDGMENT, message->getToken().size(),
      CodeType::FORBIDDEN, message->getHeader()->getMessageID());
  timer_end = std::chrono::high_resolution_clock::now();
  logger->log(SeverityLevel::DEBUG,
              "writeResponse::header_construction_duration: {} us",
              std::chrono::duration_cast<std::chrono::microseconds>(timer_end -
                                                                    timer_start)
                  .count());

  timer_start = std::chrono::high_resolution_clock::now();
  auto response = make_shared<Message>(message->getAddressIP(),
                                       message->getAddressPort(), move(header));
  timer_end = std::chrono::high_resolution_clock::now();
  logger->log(SeverityLevel::DEBUG,
              "writeResponse::message_construction_duration: {} us",
              std::chrono::duration_cast<std::chrono::microseconds>(timer_end -
                                                                    timer_start)
                  .count());

  timer_start = std::chrono::high_resolution_clock::now();
  *response += message->getToken();
  timer_end = std::chrono::high_resolution_clock::now();
  logger->log(SeverityLevel::DEBUG, "writeResponse::timer_copy_duration: {} us",
              std::chrono::duration_cast<std::chrono::microseconds>(timer_end -
                                                                    timer_start)
                  .count());

  return move(response);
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
              logger->log(SeverityLevel::TRACE, "Setting response to outbox");
              auto timer_start = std::chrono::high_resolution_clock::now();
              auto cleared = server->send(response);
              cleared.get();
              auto timer_end = std::chrono::high_resolution_clock::now();
              logger->log(SeverityLevel::DEBUG,
                          "main::response_queue_up_and_clear_duration: {} us",
                          std::chrono::duration_cast<std::chrono::microseconds>(
                              timer_end - timer_start)
                              .count());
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