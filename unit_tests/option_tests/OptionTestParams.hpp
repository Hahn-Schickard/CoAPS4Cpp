#ifndef __COAP_OPTIONS_TEST_PARAMETERS_HPP
#define __COAP_OPTIONS_TEST_PARAMETERS_HPP

#include "Option.hpp"

#include "gtest/gtest.h"

#include <tuple>

using ByteArray = std::vector<uint8_t>;
using TestParameter = std::tuple<ByteArray,       // Binary UDP representation
                                 CoAP::OptionPtr, // Decoded CoAP representation
                                 std::string      // test parameter name
                                 >;

const std::vector<TestParameter> makeTestParams();

struct OptionTestNameGenerator {
  std::string
  operator()(const testing::TestParamInfo<TestParameter> &parameter) const {
    return std::get<std::string>(parameter.param);
  }
};
#endif //__COAP_OPTIONS_TEST_PARAMETERS_HPP