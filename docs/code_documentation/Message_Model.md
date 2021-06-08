# Message Model
`CoAP::Socket` defines an internal `CoAP::Message` model, which is used to generate **CoAP Datagrams**. Any **CoAP Message** consists of sender/receiver IP address and port information, **Header** and **Token**, with potential to have **Options** pack and a **Payload**. 

## Header
Each `CoAP::Message` contains a 4 byte long header, which is modeled as a separate class - `CoAP::Header`.  It is split into 4 fields: 

1. Message Type
2. Token Length
3. Message Class (Code Type)
4. Message Id 

### Message Type
`CoAP::Header` defines message type and class as well as token length and message id. 

As per RFC7252 standard, message headers can be one of four types: 

1. Confirmable (**CON**) - a request which expects to receive an appropriate response
2. Non Confirmable (**NCN**) - A request, which does not expect to get a response of any kind 
3. Acknowledgment (**ACK**) - a response, which indicates that either **CON** or **NCN** has been handled
4. Reset (**RST**) - a response, which indicates that either **CON** or **NCN** is missing some context or is not desired.

### Message class
`CoAP::Header` defines **Request/Response** class types declared in RFC7252, RFC2616, RFC8132 and RFC8323 standards. As per RFC7252 standard, message headers can be one of the following: 

1. Get
2. Post
3. Put
4. Delete
5. Fetch
6. iPatch
7. Ok
8. Created
9. Deleted
10. Changed
11. Content
12. Continue
13. Bad Request
14. Unauthorized
15. Bad Option
16. Forbidden
17. Not Found
18. Method Not Allowed
19. Not Acceptable
20. Request Entity Incomplete
21. Precognition Failed
22. Request Entity Too Large
23. Unsupported Content Format
24. CSM
25. Ping
26. Pong 
27. Release
28. Abort

### Token Length
`CoAP::Header` also defines the length of the Message Token, which is used to identify **Request/Response** pairs. It should follow the header definition and as per RFC7252 standard, Token length can be one of the following: 

1. 0 bytes long (No token)
2. 1 byte long
3. 2 bytes long
4. 3 bytes long
5. 4 bytes long
6. 5 bytes long
7. 6 bytes long 
8. 7 bytes long 
9. 8 bytes long 

`Message.hpp` defines a handy enumeration `TokenSize`, which can be used when creating the header. 

### Message ID 
The final part of `CoAP::Header` is a 16 bit unsigned integer, which specifies the message id and is used to detect duplicate messages and to match **ACK/RST** messages with corresponding **CON/NCN** messages. 

When generating a request, this integer can be left for the message constructor to assign, when writing a response, message id from the request should be used.

## Message Token 
As previously stated, Token follows the `CoAP::Header` and it's length is defined within it. 

Token is used to identify **Request/Response** and should be set with `Message &operator+=(std::vector<uint8_t>)` method only when building a **Response**, by taking the original Token from **Request** via `getToken()` method. Otherwise `generateToken(TokenSize)` should be used, however this method is optional for the user, since it is called during `toPacket()` execution, if no Token is available.

## Options
Each Message can also include various options which further specify the purpose of the message. 

This library provides the following CoAP options: 

1. `CoAP::Accept`
2. `CoAP::ContentFormat`
3. `CoAP::ETag`
4. `CoAP::IfMatch`
5. `CoAP::IfNoneMatch`
6. `CoAP::LocationPath`
7. `CoAP::LocationQuery`
8. `CoAP::MaxAge`
9. `CoAP::ProxyScheme`
10. `CoAP::ProxyUri`
11. `CoAP::Size1`
12. `CoAP::UriHost`
13. `CoAP::UriPath`
14. `CoAP::UriPort`
15. `CoAP::UriQuery`

Each option can be built separately via their constructors or with the provided `OptionBuilder.hpp` unit, which allows the user to build the option and expand the option map in a single line. For example: 

```cpp
CoAP::Options options;
options += CoAP::build(CoAP::OptionNumber::URI_PATH, "rd");
```

## Payload
Each Message may carry a payload. Payload types are further discussed in [Custom ContentFormat types](Custom_ContentFormat_Types.md) and payload encoding/decoding in [Message Payload and Decoders](Payload_Decoders.md)

## Message Building
To build a valid `CoAP::Message` three things are needed: 

1. Address IP in string format, to indicate receiver/sender address
2. Address port in unsigned integer format, to indicate receiver/sender port number
3. Header to define message type, class, token length and message id.

`Token`, `CoAP::Options` and `CoAP::Payload` can be added by using the addition assignment operators with the appropriate types, because all of these types are optional and not mandatory for a valid `CoAP::Message`. 

An example message would be built as follows: 

```cpp
auto header = make_shared<CoAP::Header>(
              CoAP::MessageType::CONFIRMABLE, CoAP::TokenSize::_8, CoAP::CodeType::PUT); 
auto message = make_shared<CoAP::Message>("0.0.0.0", 5683, move(header));

CoAP::Options options;
options += CoAP::build(CoAP::OptionNumber::URI_PATH, "fruits");

message += options;

message += make_shared<CoAP::PlainText>("Apple, Orange"); 
```

# UML Class Diagram
The following diagram showcases the previously explained CoAP Message Model:

![Message model](Message_Model.png)
