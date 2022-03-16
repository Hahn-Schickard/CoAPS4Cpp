#include "OptionTestParams.hpp"

#include "MessageDecoder.hpp"

using namespace CoAP;
using namespace std;

struct OptionDecodingTests : public testing::TestWithParam<TestParameter> {
  virtual void SetUp() {
    decoder_ = make_unique<MessageDecoder>();
    expected = get<OptionPtr>(GetParam());
    input = get<ByteArray>(GetParam());
  }

  unique_ptr<MessageDecoder> decoder_;
  OptionPtr expected;
  ByteArray input;
};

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