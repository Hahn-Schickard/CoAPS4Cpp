#include "HaSLL/LoggerManager.hpp"
#include "SupportedContentFormats.hpp"
#include "gtest/gtest.h"

#include <iostream>

using namespace CoAP;
using namespace HaSLL;
using namespace std;

int main(int argc, char** argv) {
  auto status = 0;
  try {
    testing::InitGoogleTest(&argc, argv);
    LoggerManager::initialise(makeDefaultRepository());
    SupportedContentFormats::addNewContentFormatType<
        ContentFormatEncodings::PlainText>();
    SupportedContentFormats::addNewContentFormatType<
        ContentFormatEncodings::CoRE_Link>();
    SupportedContentFormats::addNewContentFormatType<
        ContentFormatEncodings::Octet_Stream>();
    status = RUN_ALL_TESTS();
    cout << "Tests finished with status code: " << status << endl;
    LoggerManager::terminate();
    cout << "Logger repository terminated" << endl;
  } catch (const exception& ex) {
    cerr << "Unit test runner caught an exception: " << ex.what() << endl;
  } catch (...) {
    cerr << "Unit test runner caught an unhandled exception" << endl;
  }
  return status;
}
