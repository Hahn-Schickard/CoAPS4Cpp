#include "SupportedContentFormats.hpp"
#include "gtest/gtest.h"

using namespace CoAP;

int main(int argc, char **argv) {
  testing::InitGoogleTest(&argc, argv);
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::PlainText>();
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::CoRE_Link>();
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::Octet_Stream>();

  return RUN_ALL_TESTS();
}
