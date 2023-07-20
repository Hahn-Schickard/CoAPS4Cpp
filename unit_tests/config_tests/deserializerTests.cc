#include "Config.hpp"

#include "gtest/gtest.h"

#include <optional>

using namespace CoAP;
using namespace std;

// NOLINTBEGIN(readability-magic-numbers)
Configuration makeConfig(unsigned int port) {
  return Configuration{.address_ = nullopt, .ipv6_ = false, .port_ = port};
}

Configuration makeConfig(string address, unsigned int port) {
  return Configuration{.address_ = address, .ipv6_ = false, .port_ = port};
}

Configuration makeConfig(string address, unsigned int port, int send_timout) {
  return Configuration{.address_ = address,
      .ipv6_ = false,
      .port_ = port,
      .send_timeout_ = send_timout};
}

Configuration makeConfig(bool ipv6, unsigned int port) {
  return Configuration{.address_ = nullopt, .ipv6_ = ipv6, .port_ = port};
}

Configuration makeConfig(bool ipv6, unsigned int port, int send_timout) {
  return Configuration{.address_ = nullopt,
      .ipv6_ = ipv6,
      .port_ = port,
      .send_timeout_ = send_timout};
}

Configuration makeConfig(
    string address, bool ipv6, unsigned int port, int send_timout) {
  return Configuration{.address_ = address,
      .ipv6_ = ipv6,
      .port_ = port,
      .send_timeout_ = send_timout};
}

void expectEquals(Configuration tested, Configuration expected) {
  if (expected.address_) {
    // NOLINTNEXTLINE(bugprone-unchecked-optional-access)
    EXPECT_EQ(tested.address_.value(), expected.address_.value());
  }
  EXPECT_EQ(tested.ipv6_, expected.ipv6_);
  EXPECT_EQ(tested.port_, expected.port_);
  if (expected.send_timeout_) {
    // NOLINTNEXTLINE(bugprone-unchecked-optional-access)
    EXPECT_EQ(tested.send_timeout_.value(), expected.send_timeout_.value());
  }
}

TEST(ConfigDeserializerTests, fullStandard) {
  auto tested = getConfig("configs/fullStandard.json");
  auto expected = Configuration();

  {
    SCOPED_TRACE("Testing full standard json file");
    expectEquals(tested, expected);
  }
}

TEST(ConfigDeserializerTests, ipv4Standard) {
  auto tested = getConfig("configs/ipv4Standard.json");
  auto expected = Configuration();

  {
    SCOPED_TRACE("Testing ipv4 standard json file");
    expectEquals(tested, expected);
  }
}

TEST(ConfigDeserializerTests, minimalStandard) {
  auto tested = getConfig("configs/minimalStandard.json");
  auto expected = Configuration();

  {
    SCOPED_TRACE("Testing minimal standard json file");
    expectEquals(tested, expected);
  }
}

TEST(ConfigDeserializerTests, noTimeoutStandard) {
  auto tested = getConfig("configs/noTimeoutStandard.json");
  auto expected = makeConfig(string("0.0.0.0"), 5683);

  {
    SCOPED_TRACE("Testing no timeout standard json file");
    expectEquals(tested, expected);
  }
}

TEST(ConfigDeserializerTests, fullNonStandard) {
  auto tested = getConfig("configs/fullNonStandard.json");
  auto expected = makeConfig("127.0.0.1", true, 6666, 3000);

  {
    SCOPED_TRACE("Testing full non standard json file");
    expectEquals(tested, expected);
  }
}

TEST(ConfigDeserializerTests, ipv6Standard) {
  auto tested = getConfig("configs/ipv6Standard.json");
  auto expected = makeConfig(true, 5683);
  {
    SCOPED_TRACE("Testing ipv6 standard json file");
    expectEquals(tested, expected);
  }
}

TEST(ConfigDeserializerTests, port6666Standard) {
  auto tested = getConfig("configs/port6666Standard.json");
  auto expected = makeConfig(6666);
  {
    SCOPED_TRACE("Testing port 6666 standard json file");
    expectEquals(tested, expected);
  }
}
// NOLINTEND(readability-magic-numbers)