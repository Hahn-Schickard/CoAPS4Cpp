#include "Printer.hpp"
#include "CoRE_Link.hpp"
#include "SupportedContentFormats.hpp"

using namespace CoAP_Example;
using namespace std;

Printer::Printer(const std::string &name)
    : name_(name), stream_(name_ + ".log", ios::app) {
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

void Printer::printMessage(MessagePtr message) {
  stream_ << string(100, '=') << endl;
  stream_ << "Received a message from " << message->getAddressIP() << ":"
          << message->getAddressPort() << endl;

  printHeader(message->getHeader());
  stream_ << " Token: " << message->getTokenAsHexString() << endl;
  printOptions(message->getOptions());
  printBody(message->getPayload());
}

void Printer::printHeader(HeaderPtr header) {
  stream_ << " " << toString(header->getMesageType()) << " "
          << toString(header->getCodeType())
          << " with ID: " << header->getMessageID() << endl;
}

void Printer::printOption(OptionPtr option) {
  stream_ << "  " << toString(option->getOptionNumber()) << "  "
          << option->getAsString() << endl;
}

void Printer::printOptions(Options options) {
  if (!options.empty()) {
    stream_ << " Options list: " << endl;
    for (auto option_it : options) {
      printOption(option_it.second);
    }
  }
}

void Printer::printBody(PayloadPtr body) {
  if (body) {
    auto content_format = body->getContentFormat();
    stream_ << " Payload content format type: " << content_format->getAsString()
            << endl;
    switch (content_format->getIndex()) {
    case ContentFormatEncodings::CoRE_Link::index: {
      CoRE_Links payload = decode<CoRE_Links>(body);
      stream_ << " Payload contains: " << payload.toString() << endl;
      break;
    }
    default: {
      stream_ << "Decoder does not exist for " << content_format->getAsString()
              << " content format type" << endl;
    }
    }
  }
}