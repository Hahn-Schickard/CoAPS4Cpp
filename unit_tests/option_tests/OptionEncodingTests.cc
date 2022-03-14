#include "OptionTestParams.hpp"

#include "OptionBuilder.hpp"

using namespace CoAP;
using namespace std;

class OptionEncodingTests : public testing::TestWithParam<TestParameter> {};

TEST_P(OptionEncodingTests, canEncode) {
  auto expected = get<ByteArray>(GetParam());
  auto input = get<OptionPtr>(GetParam());

  Options options_pack;
  options_pack.emplace(input->getOptionNumber(), input);
  // To encode the option we MUST use the encode function from OptionBuilder
  auto tested = encode(options_pack);

  EXPECT_EQ(expected.size(), tested.size());
  for (unsigned i = 0; i < tested.size(); ++i) {
    EXPECT_EQ(expected[i], tested[i]);
  }
}

INSTANTIATE_TEST_SUITE_P(OptionTestsSuite, OptionEncodingTests,
                         testing::ValuesIn(makeTestParams()),
                         OptionTestNameGenerator());