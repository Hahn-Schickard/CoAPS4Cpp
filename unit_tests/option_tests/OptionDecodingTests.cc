#include "OptionTestParams.hpp"

#include "MessageDecoder.hpp"

using namespace CoAP;
using namespace std;

struct OptionDecodingTests : public testing::TestWithParam<TestParameter> {
  static void SetUpTestSuite() {
    decoder_ = make_unique<MessageDecoder>("DecoderTestSocket");
  }
  static void TearDownTestSuite() { decoder_.reset(); }

  virtual void SetUp() {
    expected = get<OptionPtr>(GetParam());
    input = get<ByteArray>(GetParam());
  }

  static unique_ptr<MessageDecoder> decoder_;
  OptionPtr expected;
  ByteArray input;
};
unique_ptr<MessageDecoder> OptionDecodingTests::decoder_ =
    unique_ptr<MessageDecoder>();

TEST_P(OptionDecodingTests, canDecode) {
  // decodeOptions() consumes the given value, so we need to make a copy of it
  // first
  auto consumable = ByteArray(input);
  auto options = decoder_->decodeOptions(consumable);

  EXPECT_EQ(1, options.size());
  EXPECT_EQ(expected->getOptionNumber(), options.begin()->first);
  auto tested = options.begin()->second;
  EXPECT_EQ(expected->isCritical(), tested->isCritical());
  EXPECT_EQ(expected->isRepeatable(), tested->isRepeatable());
  EXPECT_EQ(expected->isUnsafe(), tested->isUnsafe());

  EXPECT_EQ(expected->getValueAsString(), tested->getValueAsString());

  auto expected_value = expected->encode();
  auto tested_value = tested->encode();

  EXPECT_EQ(expected_value.size(), tested_value.size());
  for (unsigned i = 0; i < tested_value.size(); ++i) {
    EXPECT_EQ(expected_value[i], tested_value[i]);
  }
}

INSTANTIATE_TEST_SUITE_P(OptionTestsSuite, OptionDecodingTests,
                         testing::ValuesIn(makeTestParams()),
                         OptionTestNameGenerator());