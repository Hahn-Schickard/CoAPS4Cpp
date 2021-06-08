# Message Payload
To allow for easier payload type expandability, each message's **Payload** is not decoded but rather saved in binary form, requiring the use of templated `Payload encode<ContentType>(ContentType content)` and `ContentType decode(Payload payload)` functions. 

To make any sense of binary Payload, a call to the appropriate decoder is needed, you, as a user, based on the content of [ContentFormat](includes/Message/Options/ContentFormat.hpp) Option have to call the correct decoder, see [Example Runner](sources/Runner/main.cpp#52) for an idea on how to do it. 

Calling the wrong decoder type will result in a `CoAP::WrongContentFormatTypeDecoder` exception, specifying the actual type of **ContentFormatType** and the called one.

Calling a non existent decoder will result in a `CoAP::UnsupportedContentFormatTypeDecoder` exception or `CoAP::UnsupportedContentFormatTypeEncoder`. 

To avoid crashing on unhandled exceptions, wrap `CoAP::decode(PayloadPtr)` and `CoAP::encode(Format)` in a **try-catch** block.
