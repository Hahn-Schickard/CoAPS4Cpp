#ifndef __COAP_APPLICATION_UTILITY_PRINTER_HPP
#define __COAP_APPLICATION_UTILITY_PRINTER_HPP

#include "Message.hpp"

#include <fstream>
#include <memory>
#include <string>

namespace CoAP_Example {
using namespace CoAP;

struct Printer {
  Printer(const std::string& name);

  ~Printer();

  void printMessage(const MessagePtr& message, bool incoming = true);

private:
  void printHeader(const HeaderPtr& header);

  void printOption(const OptionPtr& option);

  void printOptions(const Options& options);

  void printBody(const PayloadPtr& body);

  std::string name_;
  std::fstream stream_;
};
} // namespace CoAP_Example

#endif //__COAP_APPLICATION_UTILITY_PRINTER_HPP