#include "CoRE_Link.hpp"
#include "SupportedContentFormats.hpp"
#include "gtest/gtest.h"

using namespace CoAP;
using namespace std;

using TestParameter = pair<string, CoRE_Links>;

// NOLINTBEGIN(readability-identifier-naming)
class CoRE_Link_Passing_Tests : public testing::TestWithParam<TestParameter> {};

TEST_P(CoRE_Link_Passing_Tests, canBuild) {
  try {
    auto tested = CoRE_Links(get<0>(GetParam()));
    auto expected = get<1>(GetParam());

    uint16_t core_link_format_index = ContentFormatEncodings::CoRE_Link::index;
    EXPECT_EQ(tested.getContentFormat()->getIndex(), core_link_format_index);

    auto tested_links = tested.getLinks();
    auto expected_links = expected.getLinks();

    EXPECT_EQ(tested_links.size(), expected_links.size());

    for (size_t i = 0; i < expected_links.size(); ++i) {
      EXPECT_EQ(tested_links[i].getTarget(), expected_links[i].getTarget());

      auto tested_attributes = tested_links[i].getAttributes();
      auto expected_attributes = tested_links[i].getAttributes();

      EXPECT_EQ(tested_attributes.size(), expected_attributes.size());
      if (!expected_attributes.empty()) {
        for (size_t j = 0; j < expected_attributes.size(); ++j) {
          EXPECT_EQ(tested_attributes[j].type(), expected_attributes[j].type());
          EXPECT_EQ(
              tested_attributes[j].value(), expected_attributes[j].value());
          EXPECT_EQ(tested_attributes[j].hash(), expected_attributes[j].hash());
          EXPECT_EQ(
              tested_attributes[j].encode(), expected_attributes[j].encode());
        }
      }
    }
  } catch (const exception& ex) {
    FAIL() << "Encountered an exception while building a simple CoRE Link. "
              "Exception: "
           << ex.what() << endl;
  }
}

// provided utf8 string, expected output
unordered_map<string, CoRE_Links> test_parameters;

TestParameter weirdTarget() {
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::CoRE_Link>();

  string raw_core_link = "</3304>,<3304/0>";
  CoRE_Links links = CoRE_Links();
  links += CoRE_Link("/3304", CoRE_Link::Attributes());
  links += CoRE_Link("3304/0", CoRE_Link::Attributes());

  return make_pair(raw_core_link, links);
}

TestParameter attributless_targets() {
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::CoRE_Link>();

  string raw_core_link = "<1/0>,<3/0>,<3666/0>";
  CoRE_Links links = CoRE_Links();
  links += CoRE_Link("1/0", CoRE_Link::Attributes());
  links += CoRE_Link("3/0", CoRE_Link::Attributes());
  links += CoRE_Link("3666/0", CoRE_Link::Attributes());

  return make_pair(raw_core_link, links);
}

TestParameter lwm2m_leshan() {
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::CoRE_Link>();

  string raw_core_link = "</>;rt=\"oma.lwm2m\",</1/0>,</3/0>,</6/0>,</3303/0>";
  CoRE_Links links = CoRE_Links();
  links += CoRE_Link(
      "/", CoRE_Link::Attributes{CoRE_LinkAttribute("rt", "oma.lwm2m")});
  links += CoRE_Link("/1/0", CoRE_Link::Attributes());
  links += CoRE_Link("/3/0", CoRE_Link::Attributes());
  links += CoRE_Link("/6/0", CoRE_Link::Attributes());
  links += CoRE_Link("/3303/0", CoRE_Link::Attributes());

  return make_pair(raw_core_link, links);
}

TestParameter lwm2m_anjay() {
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::CoRE_Link>();

  string raw_core_link = "</1/1>,</2>,</3/0>,</4/0>,</5/0>,</6/0>,</7/0>,</"
                         "10>;ver=\"1.1\",</10/0>,</11>,</16>,</19>,</20/0>,</"
                         "33605>,</33606/0>,</33607/0>,</33608>,</33609/0>";
  CoRE_Links links = CoRE_Links();
  links += CoRE_Link("/1/1", CoRE_Link::Attributes());
  links += CoRE_Link("/2", CoRE_Link::Attributes());
  links += CoRE_Link("/3/0", CoRE_Link::Attributes());
  links += CoRE_Link("/4/0", CoRE_Link::Attributes());
  links += CoRE_Link("/5/0", CoRE_Link::Attributes());
  links += CoRE_Link("/6/0", CoRE_Link::Attributes());
  links += CoRE_Link("/7/0", CoRE_Link::Attributes());
  links +=
      CoRE_Link("/10", CoRE_Link::Attributes{CoRE_LinkAttribute("ver", "1.1")});
  links += CoRE_Link("/10/0", CoRE_Link::Attributes());
  links += CoRE_Link("/11", CoRE_Link::Attributes());
  links += CoRE_Link("/16", CoRE_Link::Attributes());
  links += CoRE_Link("/19", CoRE_Link::Attributes());
  links += CoRE_Link("/20/0", CoRE_Link::Attributes());
  links += CoRE_Link("/33605", CoRE_Link::Attributes());
  links += CoRE_Link("/33606/0", CoRE_Link::Attributes());
  links += CoRE_Link("/33607/0", CoRE_Link::Attributes());
  links += CoRE_Link("/33608", CoRE_Link::Attributes());
  links += CoRE_Link("/33609/0", CoRE_Link::Attributes());

  return make_pair(raw_core_link, links);
}
// NOLINTEND(readability-identifier-naming)

INSTANTIATE_TEST_SUITE_P(Buildable, CoRE_Link_Passing_Tests,
    testing::Values(
        attributless_targets(), lwm2m_leshan(), lwm2m_anjay(), weirdTarget()));
