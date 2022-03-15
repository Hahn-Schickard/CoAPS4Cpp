## [0.3.1] - 2022.02.03
### Added
 - `CoAP::Configuratio` class
 - `getConfig(string)` to deserialize a json file into `CoAP::Configuration`
 - `CoAP::Socket` ctors that use `CoAP::Configuration` class
 - unit tests to test config deserialization 
 - unit tests to test CoRE Link encoding
 - a way to cancel issued requests that have not been handled yet
 - an example of how cancel requests mechanism work
 - `CoRE_LinkTargetNotFound`  expectation
 - `CoRE_LinkTargetNotTerminated`  expectation
 - `CoRE_LinkAttributeNotTerminated`  expectation
 - `CoRE_LinkAttribute`  class
 - `toTokenSize()` conversion function for safe conversion from `uint8_t` to TokenSize enum
 - `build(OptionNumber,OptionPtr)` function to `OptionBuilder`

### Changed
 - `WrongContentFormatTypeDecoder` to save actual `ContentFormatPtr` for later use
 - CoRE Link Format encoding/decoding
 - Token encoding for 0 sized tokens
 - Threadsafe_Containers to v0.4.0
 - loggerConfig.json to be under config dir, which is packaged as a default config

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
