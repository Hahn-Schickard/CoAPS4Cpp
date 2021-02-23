# Brief description

This project aims to implement an OS-agnostic CoAP Socket in C++17 standard as defined [RFC7252](https://tools.ietf.org/html/rfc7252) and the acompanying standards, which can be used as a building block for various C++17 compliant CoAP applications.

To achieve this goal, this project uses a standalone version of [ASIO](https://think-async.com/Asio/) library as a foundation for the UDP communication and socket abstraction which is seperated from the CoAP Messaging model, entirety of which is hidden away by the soruce files. 

The whole communication process is logged by [HaSLL](https://git.hahn-schickard.de/hahn-schickard/software-sollutions/application-engineering/internal/cpp-projects/hasll), which is a light frontend for [SPDLog](https://github.com/gabime/spdlog) library with inbuil filesystem manager. 

Logging can be configured via [loggerConfig.json](loggerConfig.json) file or at runtime via the common [HaSLL Logger Repository Intefrace](https://git.hahn-schickard.de/hahn-schickard/software-sollutions/application-engineering/internal/cpp-projects/hasll/-/blob/master/includes/LoggerRepository.hpp)

## How does it work?
### From *UDP datagrams* to *CoAP messages*

The socket is continuously listenning for incomming *UDP datagrams* and processes them into *CoAP messages* upon reception. Once a valid message has been processed, it is pushed into a **First In First Out** (**FIFO**) threadsafe buffer of unique entries. If *UDP datagram* could not be properlly processed into a *CoAP message* an appropriate error will be logged without stopping the socket.
