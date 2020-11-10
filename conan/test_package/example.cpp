#include "LoggerRepository.hpp"

#include <iomanip>
#include <iostream>
#include <thread>

using namespace HaSLL;
using namespace std;

int main() {
  auto config = HaSLL::Configuration(
      "./log", "logfile.log", "[%Y-%m-%d-%H:%M:%S:%F %z][%n]%^[%l]: %v%$",
      HaSLL::SeverityLevel::TRACE, false, 8192, 2, 25, 100, 1);
  LoggerRepository::initialise(config);
  auto logger = LoggerRepository::getInstance().registerLoger("Example_Runner");
  LoggerRepository::getInstance().configure(SeverityLevel::TRACE);

  try {
    logger->log(SeverityLevel::INFO, "Started CoAP Server!");
    this_thread::sleep_for(1s);

  } catch (exception &e) {
    logger->log(SeverityLevel::ERROR, "Received an exception: {}", e.what());
    cerr << e.what();
  }

  logger->log(SeverityLevel::INFO, "Stopped CoAP Server!");

  exit(EXIT_SUCCESS);
}