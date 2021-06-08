# Brief description
This project aims to implement an OS-agnostic CoAP Socket in C++17 standard as defined [RFC7252](https://tools.ietf.org/html/rfc7252) and the accompanying standards, which can be used as a building block for various C++17 compliant CoAP applications.

To achieve this goal, this project uses a standalone version of [ASIO](https://think-async.com/Asio/) library as a foundation for the UDP communication and socket abstraction which is separated from the CoAP Messaging model, entirety of which is hidden away by the source files. 

The whole communication process is logged by [HaSLL](https://git.hahn-schickard.de/hahn-schickard/software-sollutions/application-engineering/internal/cpp-projects/hasll), which is a light frontend for [SPDLog](https://github.com/gabime/spdlog) library with inbuilt filesystem manager. 

Logging can be configured via [loggerConfig.json](loggerConfig.json) file or at runtime via the common [HaSLL Logger Repository Interface](https://git.hahn-schickard.de/hahn-schickard/software-sollutions/application-engineering/internal/cpp-projects/hasll/-/blob/master/includes/LoggerRepository.hpp)

## Receiving messages
The socket is continuously listening for incoming *UDP datagrams* and processes them into *CoAP messages* upon reception. Once a valid message has been processed, either a provided `CoAP::Socket::ApplicationCallbackPtr`, or if inheritance is used, the real implementation of `CoAP::Socket::handleReceived(MessagePtr)` is called. This call is executed in a separate thread, so as not to block the handling of incoming/outgoing messages on the actual socket, thus allowing the user to request for more data with `CoAP::Socket::request(MessagePtr)` method. 

## Sending messages
The user of `CoAP::Socket` class is also able to dispatch **Requests** and **Responses** outside of `CoAP::Socket::handleReceived(MessagePtr)` scope via the appropriate `CoAP::Socket::request(MessagePtr)` and `CoAP::Socket::respond(MessagePtr)` methods, both of which *block* until a message has been sent, or *throw* an exception on failure. 

Both `CoAP::Socket::request(MessagePtr)` and `CoAP::Socket::respond(MessagePtr)` may *throw* four types of specialized exceptions in addition to standard `std::exception`: 

1. `CoAP::FailedToDespatchMessage`, which is thrown when the underlying **send** operation could not be sent within the alloted amount of time. 
2. `CoAP::MessageAlreadyDispatched`, which is thrown when by `CoAP::Socket::request(MessagePtr)` method, when a message with the same Token and Message ID has been dispatched. 
3. `CoAP::NotARequest`, which is thrown by `CoAP::Socket::request(MessagePtr)` method, when message type is not of `CoAP::MessageType::CONFIRMABLE` type
4. `CoAP::NotAResponse`, which is thrown by `CoAP::Socket::respond(MessagePtr)` method, when message type is not of `CoAP::MessageType::NON_CONFIRMABLE`,  `CoAP::MessageType::ACKNOWLEDGMENT` or `CoAP::MessageType::RESET` type

### Transmission Timeout
As previously discussed, `CoAP::FailedToDespatchMessage` exception is thrown if **send** operation exceeds **Transmission Timeout** value. By default this value is set to 2 seconds, but the user is able to change this value via Preprocessor Macro, or when constructing `CoAP::Socket` object. **Transmission Timeout** is measured in milliseconds, for finer control of the timeout, however it is recommended to leave this value as is.

## Starting the socket
To start listening for incoming messages as well as dispatch **Requests/Responses** the user needs to first start the socket via `CoAP::Socket::start()` method. This method spawns two separate threads, one for the internal `CoAP::SocketServiceInterface` implementation and one for the provided `CoAP::Socket::ApplicationCallbackPtr`, any `std::exception` that occur while running the threads are handled and logged by the internal logger, however it is still recommended to implement `CoAP::Socket::ApplicationCallbackPtr` callback with **try-catch** block as well as wrap `CoAP::Socket::start()` with a separate **try-catch** block, since exceptions can be thrown by the internal `CoAP::SocketServiceInterface` implementation itself. 

## Stopping the socket
To facilitate graceful shutdown, or restart, stop functionality is provided to the `CoAP::Socket`. To stop an already running socket, the user needs to call `CoAP::Socket::stop()` method. This method cancels any not in progress operations, waits for all of the current operations to finish and then closes the internal **socket**. Stopping the `CoAP::Socket` will join the spawned  `CoAP::SocketService` and `CoAP::Socket::ApplicationCallbackPtr` threads as well. Once stopped all of the queued up, not in progress operations will be canceled and thus not executed once `CoAP::Socket::start()` is called again. 

**TAKE HEED OF YOUR `CoAP::Socket::ApplicationCallbackPtr` IMPLEMENTATION**. If it is implemented in such a way as to get stuck on a blocking operation or an endless cycle, `CoAP::Socket::stop()`  will never exit!

