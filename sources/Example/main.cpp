#include "Client.hpp"
#include "ConfigSerializer.hpp"
#include "LoggerRepository.hpp"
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

    cout << "CoAPS4Cpp Ping-Pong example" << endl;
    cout << "In this example two separate CoAP::Socket instances are created "
            "to showcase communication via CoAP on the loopback network "
            "adapter. The entire program runs for approximately 5 seconds"
         << endl;
    cout << "The following describes each event as it happens in chronological "
            "order."
         << endl
         << endl;
    cout << "1. CoAP_Example::Client opens a CoAP::Socket at 0.0.0.0:56583"
         << endl;
    cout << "2. CoAP_Example::Server opens a CoAP::Socket at 0.0.0.0:5683"
         << endl;
    cout << "CoAP_Example::Client initiates by sending a Ping via PUT Request "
            "with URI-Path Option \"Ping\" value to CoAP_Example::Server"
         << endl;
    cout << "3. CoAP_Example::Server waits for a Ping PUT Request, once "
            "received "
            "Server queries the sender with GET Request."
         << endl;
    cout << "4. CoAP_Example::Client responds to GET Request with ACK CONTENT "
            "Response with URI-Path Options with \"Cat\" and \"Dog\" values to "
            "CoAP_Example::Server"
         << endl;
    cout << "5. CoAP_Example::Server Server queries the sender with FETCH "
            "Request "
            "with URI-Query Option with value \"Animals\"."
         << endl;
    cout
        << "6. CoAP_Example::Client receives a FETCH Request and sleeps for 10 "
           "ms to simulate a request that takes a while to respond to."
        << endl;
    cout << "7. While CoAP_Example::Client is processing the FETCH request "
            "CoAP_Example::Server cancels it and discards the allocated future "
            "result"
         << endl;
    cout << "8. CoAP_Example::Server Server responds to inital Ping reques by "
            "sending ACK CREATED Response with  URI-Path Option with value "
            "\"Pong\"."
         << endl;
    cout << "9. CoAP_Example::Client finishes processing FETCH Request and "
            "dispatches it to CoAP_Example::Server, but the server is no "
            "longer interested in it so the underlying Socket of "
            "CoAP_Example::Server logs a warning for an orphaned response"
         << endl;
    cout << "10. CoAP_Example::Client receives a ACK CREATED Response with "
            "URI-Path Option with value \"Pong\" and stops all comunication."
         << endl;
    cout << "11. Main thread sleeps for 5 seconds" << endl;
    cout << "12. CoAP_Example::Client is stopped" << endl;
    cout << "13. CoAP_Example::Server is stopped" << endl;
    cout << "14. Example program finishes execution and closes down." << endl;
    cout << endl;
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
      cout << "Started CoAP Server and Client!" << endl;
      logger->log(SeverityLevel::INFO, "Started CoAP Server and Client!");

      try {
        auto client_request_future = async(
            launch::async,
            [&](string ip, size_t port) -> string {
              cout << "Client is Dispatching a Write Request to " << ip << ":"
                   << to_string(port) << endl;
              client->writeRequest(ip, port);
              return "Client Request Dispatched and Server Response Handled!";
            },
            server->getAddress(), server->getPort());

        this_thread::sleep_for(5s);
        cout << client_request_future.get() << endl;
      } catch (const exception &ex) {
        cerr
            << "Client could not dispatch a write request due to an exception: "
            << ex.what() << endl;
        exit(EXIT_FAILURE);
      }
      if (server) {
        server->stop();
        cout << "CoAP Server was stopped!" << endl;
        logger->log(SeverityLevel::INFO, "CoAP Server was stopped!");
        server.reset();
        cout << "CoAP Server was destroyed!" << endl;
        logger->log(SeverityLevel::INFO, "CoAP Server was destroyed!");
      }
      if (client) {
        client->stop();
        cout << "CoAP Client was stopped!" << endl;
        logger->log(SeverityLevel::INFO, "CoAP Client was stopped!");
        client.reset();
        cout << "CoAP Client was destroyed!" << endl;
        logger->log(SeverityLevel::INFO, "CoAP Client was destroyed!");
      }
    } catch (const exception &e) {
      logger->log(SeverityLevel::ERROR, "Received an exception: {}", e.what());
      cerr << "Received an exception: " << e.what();
    }

    cout << "Program finished" << endl;
    exit(EXIT_SUCCESS);
  } catch (const exception &ex) {
    cerr << "Received an exception: " << ex.what();
    exit(EXIT_FAILURE);
  }
}