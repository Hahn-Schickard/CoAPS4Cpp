#ifndef __COAP_APPLICATION_UTILITY_PRINTER_HPP
#define __COAP_APPLICATION_UTILITY_PRINTER_HPP

#include "Message.hpp"

#include <fstream>
#include <memory>
#include <string>

namespace CoAP_Example {
using namespace CoAP;

struct Printer {
  Printer(const std::string &name);

  ~Printer();

  void printMessage(MessagePtr message, bool incoming = true);

private:
  void printHeader(HeaderPtr header);

  void printOption(OptionPtr option);

  void printOptions(Options options);

  void printBody(PayloadPtr body);

  std::string name_;
  std::fstream stream_;
};
} // namespace CoAP_Example

#endif //__COAP_APPLICATION_UTILITY_PRINTER_HPP