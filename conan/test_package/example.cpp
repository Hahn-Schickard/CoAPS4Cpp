#include "CoAP/Server.hpp"
#include "LoggerRepository.hpp"

#include <chrono>
#include <iostream>
#include <memory>

using namespace HaSLL;
using namespace CoAP;
using namespace std;

int main() {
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
      this_thread::sleep_for(chrono::seconds(1));
      server->stop();
    } catch (exception &ex) {
      logger->log(SeverityLevel::ERROR, "Received an exception {}", ex.what());
    }
    logger->log(SeverityLevel::INFO, "CoAP Server was stopped!");
    exit(EXIT_SUCCESS);
  } catch (const exception &ex) {
    cerr << ex.what();
    exit(EXIT_FAILURE);
  }
}