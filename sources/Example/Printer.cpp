#include "Printer.hpp"
#include "CoRE_Link.hpp"
#include "SupportedContentFormats.hpp"

using namespace CoAP_Example;
using namespace std;

// NOLINTBEGIN(readability-magic-numbers)
Printer::Printer(const std::string& name)
    : name_(name), stream_(name_ + ".log", ios::out) {
  uint8_t filler_length = 100;
  if (name_.size() + 8 < 100) {
    filler_length -= name_.size();
    filler_length -= 8; // subtract " STARTED"
    filler_length /= 2; // spilt for both sides
  } else {
    filler_length = 0;
  }
  stream_ << string(filler_length, '~') << name_ << " STARTED"
          << string(filler_length, '~') << endl;
}

Printer::~Printer() {
  uint8_t filler_length = 100;
  if (name_.size() + 8 < 100) {
    filler_length -= name_.size();
    filler_length -= 8; // subtract " STOPPED"
    filler_length /= 2; // spilt for both sides
  } else {
    filler_length = 0;
  }
  stream_ << string(filler_length, '~') << name_ << " STOPPED"
          << string(filler_length, '~') << endl;
  stream_.flush();
}

void Printer::printMessage(const MessagePtr& message, bool incoming) {
  stream_ << string(100, '=') << endl;
  stream_ << (incoming ? "Received a message from " : "Sending a message to ")
          << message->getAddressIP() << ":" << message->getAddressPort()
          << endl;

  printHeader(message->getHeader());
  stream_ << " Token: " << message->getToken()->hexify() << endl;
  printOptions(message->getOptions());
  printBody(message->getPayload());
}

void Printer::printHeader(const HeaderPtr& header) {
  stream_ << " " << toString(header->getMessageType()) << " "
          << toString(header->getCodeType())
          << " with ID: " << header->getMessageID() << endl;
}

void Printer::printOption(const OptionPtr& option) {
  stream_ << "  " << toString(option->getOptionNumber()) << "  "
          << option->getValueAsString() << endl;
}

void Printer::printOptions(const Options& options) {
  if (!options.empty()) {
    stream_ << " Options list: " << endl;
    for (const auto& option_it : options) {
      printOption(option_it.second);
    }
  }
}

void Printer::printBody(const PayloadPtr& body) {
  if (body) {
    auto content_format = body->getContentFormat();
    stream_ << " Payload content format type: " << content_format->getName()
            << endl;
    switch (content_format->getIndex()) {
    case ContentFormatEncodings::CoRE_Link::index: {
      CoRE_Links payload = decode<CoRE_Links>(body);
      stream_ << " Payload contains: " << payload.encode() << endl;
      break;
    }
    default: {
      stream_ << "Decoder does not exist for " << content_format->getName()
              << " content format type" << endl;
    }
    }
  }
}
// NOLINTEND(readability-magic-numbers)