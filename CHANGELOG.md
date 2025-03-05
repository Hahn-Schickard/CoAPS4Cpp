# Changelog
## [0.6.0] - 2026.03.05
### Added
 - windows 10 build support

### Changed
 - Nonempty_Pointer dependency usage to confirm with new Nonempty package
 - HaSLL dependency to v0.4.0
 - `logger_->log(SeverityLevel::*,...)` calls to `logger->[LEVEL](...)`
 - `MessageType` enum values into Camel_Case
 - `CodeType` enum values into Camel_Case
 - `OptionNumber` enum values into Camel_Case

## [0.5.6] - 2023.07.28
### Removed 
 - code coverage hooks from conan package 

## [0.5.5] - 2023.07.20
### Changed
 - conan recipe to use conan v2 syntax
 - CMake requirement to 3.24
 - conan cmake integration to use conan v2 engine
 - various getter methods to be `const`

## [0.5.4] - 2023.07.06 
### Changed 
 - HSCUL dependency to fuzzy v0.3
 
## [0.5.3] - 2023.06.30
### Changed 
 - Threadsafe_Containers dependency to fuzzy v0.8

### Removed 
  - direct Nonempty_Pointer dependency in favor of indirect one via Threadsafe_Containers

## [0.5.2] - 2022.11.23
### Changed
 - logged `INFO` messages to `TRACE` in `SocketServiceRunner` 
 - refactored logger calls
 - log messages in `SocketServiceRunner::handleResponse()` to log Token as a hex value

## [0.5.1] - 2022.11.16
### Changed
 - conan packaging recipe
 - HaSLL dependency to fuzzy v0.3
 - HSCUL dependency to fuzzy v0.2
 - Nonempty_Pointer dependency to fuzzy v0.1
 - Threadsafe_Containers dependency to fuzzy v0.6

## [0.5.0] - 2022.09.29
### Changed
- nlohman_json dependency to v3.11.1
- HaSLL dependency to v0.3.1
- asio dependency to v1.24.0
- Threadsafe_Containers to v0.6.0
- Nonempty_Pointer to v0.1.2
- `MessageType::getMesageType()` into `MessageType::getMessageType()`
- Logger.hpp includes into HaSLL/Logger.hpp
- LoggerRepository.hpp includes into HaSLL/LoggerManager.hpp
- `HaSLL` namespace usage into `HaSLI` namespace, where relevant
- `LoggerRepository::getInstance().*` calls into `LoggerManager::*`
- `std::shared_ptr<HaSLL::Logger>` into `HaSLI::LoggerPtr`

### Removed
 - explicit `~MessageDecoder()`
 - explicit `~SocketService()`
 - explicit `~SocketServiceRunner()` 

## [0.4.0] - 2022.04.07
### Added 
 - nlohman_json v3.7.3 dependency 
 - `CoAP::Configuration` class
 - `getConfig(string)` to deserialize a json file into `CoAP::Configuration`
 - example SocketConfig.json
 - unit tests to test config deserialization 
 - `RequestNotFound` exception 
 - `RequestCanceled` exception
 - `NotANotification` exception
 - `SocketServiceInterface::cancelRequest(MessagePtr)` definition
 - `Socket::cancelRequest(MessagePtr)` facade
 - `SocketServiceRunner::cancelRequest(MessagePtr)` implementation
 - `CoRELinkAttribute::VERSSION` enum value
 - `CoRE_LinkTargetNotFound` exception 
 - `CoRE_LinkTargetNotTerminated` exception
 - `CoRE_LinkAttributeNotTerminated` exception
 - `CoRE_LinkAttribute` struct
 - `CoRE_Link::getAttributes()` 
 - unit tests to test CoRE Link encoding
 - HSCUL v0.2.0 dependency
 - `INTERNAL_SERVER_ERROR`, `NOT_IMPLEMENTED`, `BAD_GATEWAY`, `SERVICE_UNAVAILABLE`, `GATEWAY_TIMEOUT` and `PROXYING_NOT_SUPPORTED`  definitions to `CodeType` enum 
 - Doxygen module groups
 - `Token` class to group all `Message::getToken*` methods under one class
 - Nonempty_Pointer v0.1.1 dependency
 - `MessageBuilder` class to replace `Message& Message::operator+=(...)` methods 
 - `MessageDecoder` class to simplify internal `SocketServiceInterface` implementation
 - `Accept::getValue()` method
 - `ContentFormat::getName()` method
 - `ETag::getValue()` method
 - `IfMatch::getValue()` method
 - `LocationPath::getValue()` method
 - `LocationQuery::getValue()` method
 - `ProxyScheme::getValue()` method
 - `ProxyUri::getValue()` method
 - `UriHost::getValue()` method
 - `UriPath::getValue()` method
 - `UriPort::getValue()` method
 - `UriQuery::getValue()` method
 - `Observe` option
 - `OptionPtr build(OptionNumber option, size_t value)`
 - `OptionPtr build(OptionNumber option, OptionPtr value)`
 - `OptionPtr build(OptionNumber option, std::vector<uint8_t> value)`
 - `Payload` ctor with `ContentFormatPtr` as an argument
 - `Payload::encode()`
 - `Socket` ctors that accept `const char*` as a given IP 
 - `Socket::notify(MessagePtr)` method to dispatch a notification 
 - logging capabilities to various internal modules

### Changed
 - `CoAP::Socket` ctors to use `CoAP::Configuration` class 
 - `CoRE_Link` implementation
 - `CoRE_Link::toString()` into `CoRE_Link::encode()`
 - Threadsafe_Containers to v0.5.0 
 - `TokenSize` enum to be defined inside `Token` class   
 - `CoRE_Links::splitTarget()` to use `HSCUL::split()` function
 - `Header` ctors to use `uint8_t` as token length argument 
 - `Header::toPacket()` into `Header::encode()`
 - `Message::toHexString()` to use `HSCUL::hexify()` function
 - `Message` ctor to accept `TokenPtr`, `HeaderPtr`, `Options` and `PayloadPtr` as it's arguments 
 - `Option::getValue()` into `Option::encode()` 
 - `Option::getAsString()` into `Option::getValueAsString()`
 - `Option::option_size_` field modifier to be `protected` instead of `private`
 - `Option` ctor argument order
 - `Accept` option ctor implementation to use `HSCUL::actualSize()` function when detecting argument data size
 - default `Accept` value to be `PlainText`
 - `ContentFormat` option ctor implementation to use `HSCUL::actualSize()` function when detecting argument data size
 - `ETag` option implementation to be conformant with the RFC7252 standard
 - `IfMatch` option implementation to be conformant with the RFC7252 standard
 - `IfNoneMatch` option implementation to be conformant with the RFC7252 standard
 - default `MaxAge` value to be 60 seconds
 - `MaxAge::getValue()` method to return `uint32_t` bit value
 - `ProxyScheme` default to be set to `"coap"` 
 - `ProxyUri` default to be `"coap://localhost"`
 - `Size1` default to be 0
 - `Size1::value_` field to be saved as `uint32_t` bits
 - `UriHost` default to be `"localhost"`
 - `UriPath` default to be an empty string
 - `UriQuery` default to be an empty string
 - `Payload` ctors to set Network Byte Order for given byte vectors by default 
 - `Payload` ctor to accept a falg for `HSCUL::setByteOrder()` 
 - `Payload::getBytes()` to accept a flag for `HSCUL::setByteOrder()`
 - Example `Server` and `Client` implementations to showcase `MessageBuilder`
 - `Header` implementation to use unit-wide `static constexpr` instead of pre-processor macro definitions
 - `Message` implementation to use unit-wide `static constexpr` instead of pre-processor macro definitions

### Fixed
 - IPv6 deserialization

### Removed
 - Utilities module
 - `ContentFormat::getValue()` 
 - `Header::fromPacket()` method
 - `Message& Message::operator+=(...)` methods
 - `Message::getTokenHash()` method
 - `Message::getTokenAsHexString()` method
 - `Message::getTokensize()` method
 - `OptionPtr build(OptionNumber option, uint16_t value)` 
 - `OptionPtr build(OptionNumber option, uint64_t value)`
 - `OptionPtr build(OptionPtr previous, std::deque<uint8_t> &options)`
 - `Size1::getAsLong`
 - `UriPort::getAsShort`

## [0.3.0] - 2021.07.06
### Added 
 - `CoAP_Example::Server` 
 - `CoAP_Example::Client` 
 - `CoAP_Example::Printer`  
 - `CoAP_Example::MessageObjectType`  
 - Ping-Pong example with `CoAP_Example::Client`  and `CoAP_Example::Server` 
 - `CoAP::Socket::getPort()`
 - `CoAP::Socket::getAddress()` 
 - `CoAP::hexify(std::vector<uint8_t>);` to a byte stream to hex string for debugging/logging
 - `CoAP::Message::getTokenAsHexString()` method to convert Token as a hex string for debugging/logging
 - `CoAP::Message::toHexString()` method to convert the UDP datagram of the message to a hex string for debugging/logging
 - `CoAP::`CoRE_Link::splitTarget()``  method to allow the user custom content splitting 
 - `CoAP::build(OptionNumber,uint16_t)` for Options with 16 bit values
 - `CoAP::build(OptionNumber,uint64_t)` for Options with 32 bit values
 - overloaded assignment operator `Options &operator+=(Options &,const OptionPtr &)` for easier Options building
 - `CoAP::SocketServiceInterface::request(MessagePtr)` method
 - `CoAP::SocketServiceInterface::respond(MessagePtr)` method
 - `ReceptionHandler` to SocketServiceInterface 
 - `MessageAlreadyDispatched` exception 
 - `FailedToDespatchMessage` exception
 - `NotARequest` exception
 - `NotAResponse` exception
 - `CoAP::Socket::request(MessagePtr)` method
 - `CoAP::Socket::respond(MessagePtr)` method
 - Message send timeout value
 - functionality to request for more data while responding to an incoming message
 - run-clang-tidy.py utility
 - run-clang-format.py utility

### Changed
 - internal `PrimitiveConverter` utility to use actual size of a given integer instead of a maximum defined integer size
 - `CoAP::Header` ctor to use `CoAP::TokenSize` enum instead of naked uint8_t value
 - `HaSLL::Logger` to be managed by `CoAP::SocketServiceRunner` instead of `CoAP::Socket`
 - internal socket implementation, from buffer based push-pull message transaction to event like callback call
 - public documentation to reflect the changes
 - ASIO library dependencies to v1.18.2

### Removed 
 - `CoAP::Socket::send(MessagePtr)` method
 - `COAP::Socket::getInbox()` method 
 - `HaSLL::Logger` from `CoAP::Socket`
 - `CoAP::SocketServiceInterface::send(MessagePtr)` method

## [0.2.4] - 2021.04.27
### Fixed
 - CMakeLists.txt typo for Message Network Byte Order option
 - Fixed a copy-paste error for unhandled expectation logging in handleIncomingMessage

### Changed
 - ContentFormat to default to PlainText encoding when no argument is provided

## [0.2.3] - 2021.03.02
### Changed
 - Socket ctor implementations to fix address already in use issue

## [0.2.2] - 2021.03.01
### Added 
 - Cmake option to configure Network Byte Order Endian type
 - Conan `NBLO_LSB` option to set Cmake option

### Changed
 - `toBytes(const std::string &)` to generate values based on `NBO_LSB_FLAG` 
 - `toBytes(double)` to generate values based on `NBO_LSB_FLAG` 
 - `toBytes(size_t, size_t = sizeof(uint64_t))` to generate values based on `NBO_LSB_FLAG` 

# [0.2.1] - 2021.03.01
### Added
 - `actualSize()`  function to PrimitiveConverter utility

### Changed
 - `MaxAge` ctor to use `actualSize()` 
 - `Size1` ctor to use `actualSize()` 
 - `UriPort` ctor to use `actualSize()` 
 - `Accept` ctor to use `actualSize()` 
 - `ContentFormat ctor to use `actualSize()` 
 - `toBytes(size_t)` method to accept a size parameter
 - `OptionBuilder build(OptionNumber,string)` method's Accept case to allocate int_value locally
 - `OptionBuilder encode(Options)` method to allocate current option locally
 - `Options` alias to use multimap instead of unordered_multimap

### Removed 
 - superfluous `MaxAge` ctors 
 - superfluous `Size1` ctors 
 - superfluous `UriPort` ctors 

## [0.2.0] - 2021.02.23
### Added
 - `generateToken()` method to Message class
 - `getTokenHash()` method to Message class
 - `size()` method to Header class
 - `Socket` pointer alias

### Changed 
 - `Server` class into Socket class
 - `SocketInterface` into `SocketServiceInterface`
 - `CoAP_Message` cmake object library into a standard library
 - Documentation mentions of Server into Socket
 - Readme mentions of Server into Socket

### Removed
 - Unused `Payload_Decoder` cmake files

## [0.1.0] - 2021.01.18
### Added
 - `Payload` decoder
 - `Content_Format_Types`
 - Separate `Payload` class
 - install directory to [ROOT_INSTALL]/CoAP
 - `InboxWrapper`
 - `SocketService`
 - `SocketServiceRunner`
 - `handleIncomingMessage()`
 - separate send method with promise to a future of sent message
 - Documentation to doxygen
 - Message model class diagram
 - Communication flow chart 

### Changed
 - Example main.cpp to better reflect usage
 - Option builder
 - `CoAP_Header` into `Header`
 - `CoAP_Message` into `Message`
 - `CoAP_Option` into `Option`
 - message hash calculation to use header data only
 - internal FIFO buffer type to HashSet
 - interlaced read-write to endless read job
 - write service into async job
 - Message decoding to be a part of SocketService
 - Thread-safe Containers to v0.2.2
 - TDC4CPP17 into Thread-safe Containers


## Initial Commit
### Added
 - Moved CoAP Server Implementation from LwM2M Server Project 
