#include "Accept.hpp"
#include "ContentFormat.hpp"
#include "ETag.hpp"
#include "IfMatch.hpp"
#include "IfNoneMatch.hpp"
#include "LocationPath.hpp"
#include "LocationQuery.hpp"
#include "MaxAge.hpp"
#include "ProxyScheme.hpp"
#include "ProxyUri.hpp"
#include "Size1.hpp"
#include "UriHost.hpp"
#include "UriPath.hpp"
#include "UriPort.hpp"
#include "UriQuery.hpp"

#include "OptionBuilder.hpp"
#include "SupportedContentFormats.hpp"

#include "gtest/gtest.h"

#include <cmath>
#include <tuple>

using namespace CoAP;
using namespace std;

using ByteArray = vector<uint8_t>;
using TestParameter = tuple<ByteArray, // expected result
                            OptionPtr, // test input
                            string     // test name
                            >;

class OptionEncodingTests : public testing::TestWithParam<TestParameter> {};

TEST_P(OptionEncodingTests, canEncode) {
  auto expected = get<0>(GetParam());
  auto input = get<1>(GetParam());

  Options options_pack;
  options_pack.emplace(input->getOptionNumber(), input);
  // To encode the option we MUST use the encode function from OptionBuilder
  auto tested = encode(options_pack);

  EXPECT_EQ(expected.size(), tested.size());
  for (unsigned i = 0; i < tested.size(); ++i) {
    EXPECT_EQ(expected[i], tested[i]);
  }
}

TestParameter addTestParam(string test_name, OptionPtr test_input,
                           ByteArray test_expectation) {
  return make_tuple(test_expectation, test_input, test_name);
}

vector<TestParameter> makeTestParams() {
  // To be able to build all of the options that use content format types, we
  // first need to declare them
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::PlainText>();
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::CoRE_Link>();
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::Octet_Stream>();

  vector<TestParameter> result;
  // predifine content format values
  auto plain_text = ContentFormatEncodings::PlainText::index;
  auto core_link = ContentFormatEncodings::CoRE_Link::index;
  auto octets = ContentFormatEncodings::Octet_Stream::index;

  // Content Format
  result.emplace_back(addTestParam("ContentFormat_PlainText",
                                   make_shared<ContentFormat>(plain_text),
                                   ByteArray{0xC0}));
  result.emplace_back(addTestParam("ContentFormat_CoRE_Link",
                                   make_shared<ContentFormat>(core_link),
                                   ByteArray{0xC1, 0x28}));
  result.emplace_back(addTestParam("ContentFormat_OctetStream",
                                   make_shared<ContentFormat>(octets),
                                   ByteArray{0xC1, 0x2A}));
  // Accept
  result.emplace_back(addTestParam("Accept_PlainText",
                                   make_shared<Accept>(plain_text),
                                   ByteArray{0xD1, 0x04, 0x00}));
  result.emplace_back(addTestParam("Accept_CoRE_Link",
                                   make_shared<Accept>(core_link),
                                   ByteArray{0xD1, 0x04, 0x28}));
  result.emplace_back(addTestParam("Accept_OctetStream",
                                   make_shared<Accept>(octets),
                                   ByteArray{0xd1, 0x04, 0x2A}));
  // ETAG
  result.emplace_back(addTestParam(
      "ETag_1234", make_shared<ETag>(vector<uint8_t>{0x01, 0x02, 0x03, 0x04}),
      ByteArray{0x44, 0x01, 0x02, 0x03, 0x04}));
  // IfMatch
  result.emplace_back(addTestParam(
      "IfMatch_1234",
      make_shared<IfMatch>(vector<uint8_t>{0x01, 0x02, 0x03, 0x04}),
      ByteArray{0x14, 0x01, 0x02, 0x03, 0x04}));
  // IfNoneMatch
  result.emplace_back(
      addTestParam("IfNoneMatch", make_shared<IfNoneMatch>(), ByteArray{0x50}));
  // LocationPath
  result.emplace_back(addTestParam(
      "LocationPath_default", make_shared<LocationPath>(), ByteArray{0x80}));
  result.emplace_back(addTestParam("LocationPath_RD",
                                   make_shared<LocationPath>("RD"),
                                   ByteArray{0x82, 0x52, 0x44}));
  // LocationQuery
  result.emplace_back(addTestParam("LocationQuery_default",
                                   make_shared<LocationQuery>(),
                                   ByteArray{0xD0, 0x07}));
  result.emplace_back(
      addTestParam("LocationQuery_apple", make_shared<LocationQuery>("apple"),
                   ByteArray{0xD5, 0x07, 0x61, 0x70, 0x70, 0x6C, 0x65}));
  // MaxAge
  result.emplace_back(addTestParam("MaxAge_default", make_shared<MaxAge>(),
                                   ByteArray{0xD1, 0x01, 0x3C}));
  result.emplace_back(addTestParam("MaxAge_0", make_shared<MaxAge>(0),
                                   ByteArray{0xD1, 0x01, 0x00}));
  result.emplace_back(addTestParam("MaxAge_10", make_shared<MaxAge>(10),
                                   ByteArray{0xD1, 0x01, 0x0A}));
  result.emplace_back(
      addTestParam("MaxAge_max_value", make_shared<MaxAge>(pow(2, 32) - 1),
                   ByteArray{0xD4, 0x01, 0xFF, 0xFF, 0xFF, 0xFF}));
  // ProxyScheme
  result.emplace_back(
      addTestParam("ProxyScheme_default", make_shared<ProxyScheme>(),
                   ByteArray{0xD4, 0x1a, 0x63, 0x6F, 0x61, 0x70}));
  result.emplace_back(addTestParam("ProxyScheme_fdp",
                                   make_shared<ProxyScheme>("fdp"),
                                   ByteArray{0xD3, 0x1A, 0x66, 0x64, 0x70}));
  result.emplace_back(
      addTestParam("ProxyScheme_http", make_shared<ProxyScheme>("http"),
                   ByteArray{0xD4, 0x1A, 0x68, 0x74, 0x74, 0x70}));
  // ProxyUri
  result.emplace_back(addTestParam(
      "ProxyUri_default", make_shared<ProxyUri>(),
      ByteArray{0xdd, 0x16, 0x03, 0x63, 0x6f, 0x61, 0x70, 0x3a, 0x2f, 0x2f,
                0x6c, 0x6f, 0x63, 0x61, 0x6c, 0x68, 0x6f, 0x73, 0x74}));
  result.emplace_back(addTestParam(
      "ProxyUri_coap", make_shared<ProxyUri>("coap://proxy1.privat"),
      ByteArray{0xdd, 0x16, 0x07, 0x63, 0x6f, 0x61, 0x70, 0x3a,
                0x2f, 0x2f, 0x70, 0x72, 0x6f, 0x78, 0x79, 0x31,
                0x2e, 0x70, 0x72, 0x69, 0x76, 0x61, 0x74}));
  result.emplace_back(addTestParam(
      "ProxyUri_http", make_shared<ProxyUri>("http://proxy2.de"),
      ByteArray{0xdd, 0x16, 0x03, 0x68, 0x74, 0x74, 0x70, 0x3a, 0x2f, 0x2f,
                0x70, 0x72, 0x6f, 0x78, 0x79, 0x32, 0x2e, 0x64, 0x65}));
  // Size1
  result.emplace_back(addTestParam("Size1_default", make_shared<Size1>(),
                                   ByteArray{0xD0, 0x2F}));
  result.emplace_back(addTestParam("Size1_10", make_shared<Size1>(10),
                                   ByteArray{0xD1, 0x2F, 0x0A}));
  result.emplace_back(
      addTestParam("Size1_max_value", make_shared<Size1>(pow(2, 32) - 1),
                   ByteArray{0xD4, 0x2F, 0xFF, 0xFF, 0xFF, 0xFF}));
  // UriHost
  result.emplace_back(addTestParam(
      "UriHost_default", make_shared<UriHost>(),
      ByteArray{0x39, 0x6c, 0x6f, 0x63, 0x61, 0x6c, 0x68, 0x6f, 0x73, 0x74}));
  result.emplace_back(
      addTestParam("UriHost_loopback", make_shared<UriHost>("0.0.0.0"),
                   ByteArray{0x37, 0x30, 0x2e, 0x30, 0x2e, 0x30, 0x2e, 0x30}));
  result.emplace_back(
      addTestParam("UriHost_custom", make_shared<UriHost>("best-host.ever"),
                   ByteArray{0x3d, 0x01, 0x62, 0x65, 0x73, 0x74, 0x2d, 0x68,
                             0x6f, 0x73, 0x74, 0x2e, 0x65, 0x76, 0x65, 0x72}));
  // UriPath
  result.emplace_back(
      addTestParam("UriPath_default", make_shared<UriPath>(), ByteArray{0xB0}));
  result.emplace_back(
      addTestParam("UriPath_custom", make_shared<UriPath>("CustomSegment"),
                   ByteArray{0xbd, 0x00, 0x43, 0x75, 0x73, 0x74, 0x6f, 0x6d,
                             0x53, 0x65, 0x67, 0x6d, 0x65, 0x6e, 0x74}));
  // UriPort
  result.emplace_back(addTestParam("UriPort_default", make_shared<UriPort>(),
                                   ByteArray{0x72, 0x16, 0x33}));
  result.emplace_back(addTestParam("UriPort_56835", make_shared<UriPort>(56835),
                                   ByteArray{0x72, 0xDE, 0x03}));
  result.emplace_back(addTestParam("UriPort_max_value",
                                   make_shared<UriPort>(pow(2, 16) - 1),
                                   ByteArray{0x72, 0xFF, 0xFF}));
  // UriQuery
  result.emplace_back(addTestParam("UriQuery_default", make_shared<UriQuery>(),
                                   ByteArray{0xD0, 02}));
  result.emplace_back(
      addTestParam("UriQuery_default", make_shared<UriQuery>("Custom"),
                   ByteArray{0xd6, 0x02, 0x43, 0x75, 0x73, 0x74, 0x6f, 0x6d}));
  return result;
}

struct OptionEncoderTestNameGenerator {
  string
  operator()(const testing::TestParamInfo<TestParameter> &parameter) const {
    return get<2>(parameter.param);
  }
};

INSTANTIATE_TEST_SUITE_P(OptionTestsSuite, OptionEncodingTests,
                         testing::ValuesIn(makeTestParams()),
                         OptionEncoderTestNameGenerator());