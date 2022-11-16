#include "CoAPS4Cpp/MessageBuilder.hpp"
#include "CoAPS4Cpp/Socket.hpp"
#include "CoAPS4Cpp/SupportedContentFormats.hpp"
#include "HaSLL/LoggerManager.hpp"
#include "HaSLL/SPD_LoggerRepository.hpp"

#include <chrono>
#include <functional>
#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <thread>
#include <vector>

using namespace HaSLL;
using namespace CoAP;
using namespace std;

void handleReceived(MessagePtr message) {
  cout << "Received " << toString(message->getHeader()->getMessageType()) << " "
       << toString(message->getHeader()->getCodeType())
       << " from: " << message->getAddressIP() << ":"
       << message->getAddressPort() << " with Token "
       << message->getToken()->hexify() << " and ID "
       << message->getHeader()->getMessageID() << endl;
  auto options = message->getOptions();
  if (!options.empty()) {
    cout << "With Options:" << endl;
    for (auto option : options) {
      cout << toString(option.first) << "  "
           << option.second->getValueAsString() << endl;
    }
  }
  if (auto payload = message->getPayload()) {
    auto content_format_found = options.find(OptionNumber::CONTENT_FORMAT);
    shared_ptr<ContentFormat> content_format;
    if (content_format_found != options.end()) {
      content_format =
          dynamic_pointer_cast<ContentFormat>(content_format_found->second);
    }
    cout << "With ";
    if (content_format) {
      cout << content_format->getName();
    } else {
      cout << payload->getContentFormat()->getName();
    }
    cout << " payload: ";
    auto bytes = payload->getBytes();
    auto plain_text_index = ContentFormatEncodings::PlainText::index;
    if (content_format && content_format->getIndex() == plain_text_index) {
      auto text = string(bytes.begin(), bytes.end());
      cout << text << endl;
    } else {
      stringstream ss;
      ss << hex << setfill('0');
      for (auto it = bytes.begin(); it != bytes.end(); ++it) {
        ss << "0x" << setw(2);
        ss << static_cast<unsigned>(*it);
        if (next(it) != bytes.end()) {
          ss << " ";
        }
      }
      cout << ss.str() << endl;
    }
  }
}

int main() {
  try {
    auto repo = make_shared<SPD_LoggerRepository>("loggerConfig.json");
    LoggerManager::initialise(repo);
    HaSLI::LoggerPtr logger = LoggerManager::registerLogger("Example_Runner");

    unique_ptr<Socket> socket;
    try {
      logger->log(SeverityLevel::INFO, "Instantiating CoAP Socket!");
      auto callback = bind(&handleReceived, placeholders::_1);
      socket = make_unique<Socket>(
          make_unique<Socket::ApplicationCallback>(callback),
          "SocketConfig.json");
      socket->start();
      logger->log(SeverityLevel::INFO, "Started CoAP Socket!");
      auto mesage_builder =
          make_unique<MessageBuilder>(socket->getAddress(), socket->getPort());
      mesage_builder->addToken(Token::TokenSize::_4);
      mesage_builder->addHeader(MessageType::NON_CONFIRMABLE, CodeType::POST);
      mesage_builder->addOption(OptionNumber::URI_PATH, "world");
      auto plain_text_index = ContentFormatEncodings::PlainText::index;
      auto content_format = make_shared<ContentFormat>(plain_text_index);
      mesage_builder->addOption(content_format);
      mesage_builder->addPayload(
          content_format, vector<uint8_t>{0x68, 0x65, 0x6C, 0x6C, 0x6F}, true);
      socket->notify(mesage_builder->getResult());
      this_thread::sleep_for(chrono::seconds(1));
      socket->stop();
    } catch (const exception& ex) {
      logger->log(SeverityLevel::ERROR, "Received an exception {}", ex.what());
    }
    logger->log(SeverityLevel::INFO, "CoAP Socket was stopped!");
    logger->log(SeverityLevel::INFO, "Integration test succeeded.");
    exit(EXIT_SUCCESS);
  } catch (const exception& ex) {
    cerr << ex.what();
    logger->log(SeverityLevel::INFO, "Integration test failed.");
    exit(EXIT_FAILURE);
  }
}
