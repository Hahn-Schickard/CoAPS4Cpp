#include "Client.hpp"
#include "ConfigSerializer.hpp"
#include "LoggerRepository.hpp"
#include "OptionBuilder.hpp"
#include "Server.hpp"

#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <memory>
#include <thread>

using namespace HaSLL;
using namespace CoAP_Example;
using namespace std;

int main() {
  try {
    auto hasll_config = deserializeConfig("config/loggerConfig.json");
    LoggerRepository::initialise(hasll_config);
    auto logger =
        LoggerRepository::getInstance().registerLoger("Example_Runner");

    cout << "Current working directory is: "
         << filesystem::current_path().generic_string() << endl;
    cout << "Client.log location: "
         << filesystem::current_path().generic_string() << "/Client.log"
         << endl;
    cout << "Server.log location: "
         << filesystem::current_path().generic_string() << "/Server.log"
         << endl;
    cout << "HaSLL log file location: "
         << filesystem::current_path().generic_string() << "/"
         << hasll_config.getLogfilePath() << endl;
    cout << "Lattest HaSLL log file location: "
         << filesystem::current_path().generic_string() << "/"
         << hasll_config.getLogfilePath() << "/"
         << hasll_config.getLogfileName() << endl;
    cout << "HaSLL configuration is set via: "
         << filesystem::current_path().generic_string() << "/loggerConfig.json"
         << endl;

    unique_ptr<Server> server;
    unique_ptr<Client> client;
    try {
      logger->log(SeverityLevel::INFO, "Instantiating CoAP Sockets!");
      server = make_unique<Server>("Server");
      client = make_unique<Client>("Client");

      server->start();
      client->start();
      logger->log(SeverityLevel::INFO, "Started CoAP Server and Client!");

      client->writeRequest(server->getAddress(), server->getPort());

      this_thread::sleep_for(5s);

      if (server) {
        server->stop();
        logger->log(SeverityLevel::INFO, "CoAP Server was stopped!");
        server.reset();
        logger->log(SeverityLevel::INFO, "CoAP Server was destroyed!");
      }
      if (client) {
        client->stop();
        logger->log(SeverityLevel::INFO, "CoAP Client was stopped!");
        client.reset();
        logger->log(SeverityLevel::INFO, "CoAP Client was destroyed!");
      }

    } catch (exception &e) {
      logger->log(SeverityLevel::ERROR, "Received an exception: {}", e.what());
      cerr << e.what();
    }
    exit(EXIT_SUCCESS);
  } catch (const exception &ex) {
    cerr << ex.what();
    exit(EXIT_FAILURE);
  }
}