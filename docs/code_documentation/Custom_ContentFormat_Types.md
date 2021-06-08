# Content Format types
*CoAP* protocol allows for user defined content types as well as some [predefined content types](https://tools.ietf.org/html/rfc7252#section-12.3) to allow the users of this library to programmatically expand the server with new `CoAP::ContentFormatType` instances and **Payload Decoding/Encoding** methods without modifying the existing library binaries, a specialized [SupportedContentFormats.hpp](includes/Message/Content_Format_Types/SupportedContentFormats.hpp) header is available. This header provides the functionally to create a new `CoAP::ContentFormatEncodings::ContentFormatEncoding` Meta type and set it to Server supported content format types via `CoAP::SupportedContentFormats::addNewContentFormatType()` call. For example: 

```cpp
SupportedContentFormats::addNewContentFormatType<ContentFormatEncodings::PlainText>();
```

This call **SHOULD** be executed before starting Server instance. 

Each Meta Type needs to have **Encoder/Decoder** methods, which is based on [ContentFormatType](includes/Message/Content_Format_Types/ContentFormatType.hpp) class. See [PlainText](sources/Message/Content_Format_Types/PlainText.cpp) for an example implementation. 