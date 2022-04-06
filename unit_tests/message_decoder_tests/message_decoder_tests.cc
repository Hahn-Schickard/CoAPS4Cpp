#include "MessageBuilder.hpp"
#include "MessageDecoder.hpp"
#include "SupportedContentFormats.hpp"

#include "gtest/gtest.h"
using namespace CoAP;
using namespace std;

namespace CoAP {
namespace ContentFormatEncodings {
using LwM2M_TLV = ContentFormatEncoding<11542, decltype("LwM2M TLV"_name)>;
}
} // namespace CoAP

TEST(MessageDecoderTests, canDecode) {
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::LwM2M_TLV>();

  MessagePtr expected;
  auto ip = "0.0.0.0";
  auto port = 5683;
  {
    auto message_builder = make_unique<MessageBuilder>(ip, port);
    auto token = message_builder->addToken(vector<uint8_t>{0x0A, 0xE2, 0x39});
    auto header = message_builder->addHeader(MessageType::ACKNOWLEDGMENT,
                                             CodeType::CONTENT, 55712);
    message_builder->addOption(OptionNumber::OBSERVE, 0);
    message_builder->addOption(OptionNumber::CONTENT_FORMAT,
                               ContentFormatEncodings::LwM2M_TLV::index);
    message_builder->addPayload(ContentFormatEncodings::LwM2M_TLV::index,
                                vector<uint8_t>{0xC1, 0x09, 0x15}, false);

    expected = message_builder->getResult();
  }

  MessagePtr tested;
  {
    auto decoder = make_unique<MessageDecoder>("EncoderTestSocket");
    vector<uint8_t> input{0x63, 0x45, 0xd9, 0xa0, 0x0a, 0xe2, 0x39, 0x60,
                          0x62, 0x2d, 0x16, 0xff, 0xc1, 0x09, 0x15};
    try {
      auto header = decoder->decodeHeader(input);
      tested = decoder->decodeMessage(header, ip, port, input);
    } catch (const exception &ex) {
      FAIL() << "Failed to decode message due to exception: " << ex.what();
    }

    { // header tests
      auto expected_header = expected->getHeader();
      auto tested_header = tested->getHeader();

      EXPECT_EQ(expected_header->getMesageType(),
                tested_header->getMesageType());
      EXPECT_EQ(expected_header->getCodeType(), tested_header->getCodeType());
      EXPECT_EQ(expected_header->getTokenLength(),
                tested_header->getTokenLength());
      EXPECT_EQ(expected_header->getMessageID(), tested_header->getMessageID());
      EXPECT_EQ(expected_header->size(), tested_header->size());
      EXPECT_EQ(expected_header->hash(), tested_header->hash());
    }
    { // token tests
      auto expected_token = expected->getToken();
      auto tested_token = tested->getToken();

      EXPECT_EQ(expected_token->size(), tested_token->size());
      EXPECT_EQ(expected_token->tokenSize(), tested_token->tokenSize());
      EXPECT_EQ(expected_token->hash(), tested_token->hash());
      EXPECT_EQ(expected_token->hexify(), tested_token->hexify());
    }
    { // option tests
      auto expected_options = expected->getOptions();
      auto tested_options = tested->getOptions();

      EXPECT_EQ(expected_options.size(), tested_options.size());

      auto expected_option = expected_options.begin();
      auto tested_option = tested_options.begin();
      while (expected_option != expected_options.end() &&
             tested_option != tested_options.end()) {

        EXPECT_EQ(expected_option->first, tested_option->first);

        auto expected_option_number =
            expected_option->second->getOptionNumber();
        auto tested_option_number = tested_option->second->getOptionNumber();
        EXPECT_EQ(expected_option_number, tested_option_number);

        auto expected_option_critical = expected_option->second->isCritical();
        auto tested_option_critical = tested_option->second->isCritical();
        EXPECT_EQ(expected_option_critical, tested_option_critical);

        auto expected_option_repeatable =
            expected_option->second->isRepeatable();
        auto tested_option_repeatable = tested_option->second->isRepeatable();
        EXPECT_EQ(expected_option_repeatable, tested_option_repeatable);

        auto expected_option_unsafe = expected_option->second->isUnsafe();
        auto tested_option_unsafe = tested_option->second->isUnsafe();
        EXPECT_EQ(expected_option_unsafe, tested_option_unsafe);

        auto expected_option_size = expected_option->second->size();
        auto tested_option_size = tested_option->second->size();
        EXPECT_EQ(expected_option_size, tested_option_size);

        auto expected_option_value =
            expected_option->second->getValueAsString();
        auto tested_option_value = tested_option->second->getValueAsString();
        EXPECT_EQ(expected_option_value, tested_option_value);

        ++expected_option;
        ++tested_option;
      }
    }
    { // payload tests
      auto expected_payload = expected->getPayload();
      auto tested_payload = tested->getPayload();

      EXPECT_EQ(expected_payload->getContentFormat(),
                tested_payload->getContentFormat());

      auto expected_size = expected_payload->getBytes().size();
      auto tested_size = tested_payload->getBytes().size();
      EXPECT_EQ(expected_size, tested_size);

      auto expected_bytes = expected_payload->getBytes();
      auto tested_bytes = tested_payload->getBytes();
      for (unsigned i = 0; i < tested_size; ++i) {
        EXPECT_EQ(expected_bytes[i], tested_bytes[i]);
      }
    }
  }
}