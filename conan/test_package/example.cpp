#include "CoAP_Server.hpp"
#include "LoggerRepository.hpp"

#include <chrono>
#include <iostream>
#include <memory>
#include <thread>

using namespace HaSLL;
using namespace CoAP;
using namespace std;

int main() {
  try {
    auto config = HaSLL::Configuration(
        "./log", "logfile.log", "[%Y-%m-%d-%H:%M:%S:%F %z][%n]%^[%l]: %v%$",
        HaSLL::SeverityLevel::TRACE, false, 8192, 2, 25, 100, 1);
    LoggerRepository::initialise(config);
    auto logger =
        LoggerRepository::getInstance().registerLoger("Example_Runner");
    LoggerRepository::getInstance().configure(SeverityLevel::TRACE);
    auto logger =
        LoggerRepository::getInstance().registerLoger("Example_Runner");

    unique_ptr<Server> server;
    try {
      logger->log(SeverityLevel::INFO, "Instantiating CoAP Server!");
      server = make_unique<Server>();
      server->start();
      logger->log(SeverityLevel::INFO, "Started CoAP Server!");
      auto inbox = server->getIncomingMessages();
      if (argc > 1) {
        int sleep_period = atoi(argv[1]);
        this_thread::sleep_for(chrono::seconds(sleep_period));
      } else {
        for (;;) {
          if (auto message = inbox->front()) {
            printMessage(message);
            inbox->pop(message);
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