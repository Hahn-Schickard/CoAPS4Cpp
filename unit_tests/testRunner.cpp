#include "HaSLL/LoggerManager.hpp"
#include "HaSLL/SPD_LoggerRepository.hpp"
#include "SupportedContentFormats.hpp"
#include "gtest/gtest.h"

using namespace CoAP;
using namespace HaSLL;

int main(int argc, char** argv) {
  testing::InitGoogleTest(&argc, argv);
  auto repo = std::make_shared<SPD_LoggerRepository>();
  LoggerManager::initialise(repo);
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::PlainText>();
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::CoRE_Link>();
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::Octet_Stream>();

  return RUN_ALL_TESTS();
}
