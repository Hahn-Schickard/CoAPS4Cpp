#include "HaSLL/LoggerManager.hpp"
#include "SupportedContentFormats.hpp"
#include "gtest/gtest.h"

using namespace CoAP;
using namespace HaSLL;

int main(int argc, char** argv) {
  testing::InitGoogleTest(&argc, argv);
  LoggerManager::initialise(makeDefaultRepository());
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::PlainText>();
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::CoRE_Link>();
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::Octet_Stream>();

  return RUN_ALL_TESTS();
}
