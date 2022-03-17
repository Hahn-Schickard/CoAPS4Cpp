#include "LoggerRepository.hpp"
#include "SupportedContentFormats.hpp"
#include "gtest/gtest.h"

using namespace CoAP;

int main(int argc, char **argv) {
  testing::InitGoogleTest(&argc, argv);
  auto config = HaSLL::Configuration(
      "./log", "tests.log", "[%Y-%m-%d-%H:%M:%S:%F %z][%n]%^[%l]: %v%$",
      HaSLL::SeverityLevel::TRACE, false, 8192, 2, 25, 100, 1);
  HaSLL::LoggerRepository::initialise(config);
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::PlainText>();
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::CoRE_Link>();
  SupportedContentFormats::addNewContentFormatType<
      ContentFormatEncodings::Octet_Stream>();

  return RUN_ALL_TESTS();
}
