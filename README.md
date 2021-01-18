[![pipeline status](https://git.hahn-schickard.de/hahn-schickard/software-sollutions/application-engineering/internal/cpp-projects/coaps4cpp/badges/master/pipeline.svg)](https://git.hahn-schickard.de/hahn-schickard/software-sollutions/application-engineering/internal/cpp-projects/coaps4cpp/-/commits/master)
[![coverage report](https://git.hahn-schickard.de/hahn-schickard/software-sollutions/application-engineering/internal/cpp-projects/coaps4cpp/badges/master/coverage.svg)](https://git.hahn-schickard.de/hahn-schickard/software-sollutions/application-engineering/internal/cpp-projects/coaps4cpp/-/commits/master)

<img src="docs/code_documentation/vendor-logo.png" alt="" width="200"/>

# Constrained Application Protocol Server for C++
## Brief description

This project aims to implement an OS-agnostic CoAP Server in C++17 standard as defined [RFC7252](https://tools.ietf.org/html/rfc7252) and the acompanying standards. 

To achieve this goal, this project uses a standalone version of [ASIO](https://think-async.com/Asio/) library as a foundation for the UDP communication and socket abstraction which is seperated from the CoAP Messaging model, entirety of which is hidden away by the soruce files. 

The whole communication process is logged by [HaSLL](https://git.hahn-schickard.de/hahn-schickard/software-sollutions/application-engineering/internal/cpp-projects/hasll), which is a light frontend for [SPDLog](https://github.com/gabime/spdlog) library with inbuil filesystem manager. 

Logging can be configured via [loggerConfig.json](loggerConfig.json) file or at runtime via the common [HaSLL Logger Repository Intefrace](https://git.hahn-schickard.de/hahn-schickard/software-sollutions/application-engineering/internal/cpp-projects/hasll/-/blob/master/includes/LoggerRepository.hpp)

## How does it work?
### From *UDP datagrams* to *CoAP messages*

The socket is continuously listenning for incomming *UDP datagrams* and processes them into *CoAP messages* upon reception. Once a valid message has been processed, it is pushed into a **First In First Out** (**FIFO**) threadsafe buffer of unique entries. If *UDP datagram* could not be properlly processed into a *CoAP message* an appropriate error will be logged without stopping the socket.

### Message Model

The following diagram defines the internal CoAP Model:

![Message model](docs/images/Message_Model.png)

### Adding new **ContentFormat** types and decoders

*CoAP* protocol allows for user defined content types as well as some [predifned content types](https://tools.ietf.org/html/rfc7252#section-12.3) to allow the users of this library to programatically expand the server with new **ContentFormat** instances and **PayloadDecoder** methods without modifying the existing library binaries, a specialized [SupportedContentFormats.hpp](includes/Message/Content_Format_Types/SupportedContentFormats.hpp) header is avalable. This header provides the functionallty to create a new **SupportedContentFormat** Meta type and set it to Server supported content format types via `addNewContentFormatType() ` call. This call SHOULD be executed before starting Server instance.

Each Meta Type needs to have **Encoder/Decoder** class, which is based on [ContentFormatType](includes/Message/Content_Format_Types/ContentFormatType.hpp) class. See [PlainText](sources/Message/Content_Format_Types/PlainText.cpp) for an example implementation. 

### Message Payload and Decoders

To allow for easier payload type expandability, each message's **Payload** is not decoded but rather saved in binary form, requiring the use of templated `Payload encode<ContentType>(ContentType content)` and `ContentType decode(Payload payload)` functions. 

To make any sense of binary Payload, a call to the appropriate decoder is needed, you, as a user, based on the content of [ContentFormat](includes/Message/Options/ContentFormat.hpp) Option have to call the correct decorder, see [Example Runner](sources/Runner/main.cpp#52) for an idea on how to do it. 

Calling the wrong decoder type will result in a `WrongContentFormatTypeDecoder` exception, specifing the actual type of **ContentFormatType** and the called one.

Calling a non existant decoder will result in a `UnsupportedContentFormatTypeDecoder` exception. 

To avoid crashing on unhandled exceptions, wrap these calls in a **try-catch** block.

### `Inbox` and its usage

As staded previously, the server has an internal **FIFO** buffer, where it stores processed *CoAP Messages*, this buffer is exposed via a wrapper class called [InboxPtr](includes/Server/InboxWrapper.hpp). `InboxPtr` contains to the shared **FIFO** buffer, which is owned and managed by the CoAP Server itself.  `InboxPtr` exposes four get methods (`MessagePtr front()`, `MessagePtr wait_for_front()`, `void front(MessagePtr &msg)`, `void wait_for_front(MessagePtr &msg)`) and one remove method (`bool pop(MessagePtr entry)`). 

Calling **front** method returns a copy of this message, which can be manipulated without changing the content of the `Inbox`. Calling **pop** methods requires the original message to indicate which message needs to be removed from the `Inbox`. Having seperate **front** and **pop** methods allows for duplicate message protection. A typical implementation can be seen in [Runner Example](sources/Runner/main.cpp#117) where we wait until a response has been sent before **poping** the processed message. Be aware, that if you haven't processed the message long enought e.i. [MAX_RETRANSMIT has reached it's maximum value](https://tools.ietf.org/html/rfc7252#section-4.2) clients can send the same message with a new **MessageID** value, which in the eyes of the server would be a new message type and thus lead to a duplicate message. It is up to the you, dear user, to clear up messages from the `Inbox` in a timely manner.  

### Asynchrous sending

Due to the nature of *CoAP* communication, handling some incomming messages can take some amount of time, thus creating a delay in a typical **Read one - Write One** communication cycle and thus block the next avalable read. To avoid this problem `std::future<size_t> Server::send(MessagePtr message);` method is implemented as an asychrounous job for **ASIO context runner** which sets the `std::future<size_t>` value with the ammount of sent bytes upon message send completion. This **future** can be used as a synchronization point to protect against duplicate messages. The execution of this **send()** is up to **ASIO** to decide, it can happen before next **tryReceive** or during the completion of **handleIncomming**.

### Read and Write operations

The internal **UDP socket** communication is handled in the manner depicted by the followig flow chart.

![Read and Write operations](docs/images/Read-Write_FlowDiagram.png)

## Documentation

Latest stable documentation can be found [here](https://hahn-schickard.dev-hs.de/software-sollutions/application-engineering/internal/cpp-projects/coaps4cpp/). 

If you want to have the latest documentation with your changes localy, you can generate it with [Doxygen](https://github.com/doxygen/doxygen) from sources by running the follwoing: 

```bash
doxygen utility/Doxyfile 
```

This will generate an html like docunemtation at `[PROJECT_ROOT]/docs/code_documentation/html`. To use it open the `[PROJECT_ROOT]/docs/code_documentation/html/index.html` file with your browser. 

## Required dependencies
* [Python 3.7](https://www.python.org/downloads/release/python-370/)
* [conan](https://docs.conan.io/en/latest/installation.html)
