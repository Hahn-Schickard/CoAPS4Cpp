#include "Config.hpp"

#include <fstream>
#include <nlohmann/json.hpp>

using namespace std;
using json = nlohmann::json;

namespace nlohmann {

// NOLINTNEXTLINE(readability-identifier-naming)
void from_json(const json& j, CoAP::Configuration& config) {
  if (j.contains("server_address")) {
    config.address_ = j.at("server_address").get<string>();
  }
  if (j.contains("ipv6")) {
    config.ipv6_ = j.at("ipv6");
  }
  if (j.contains("send_timeout_ms")) {
    config.send_timeout_ = j.at("send_timeout_ms").get<int>();
  }
  config.port_ = j.at("server_port").get<int>();
}
} // namespace nlohmann

namespace CoAP {
Configuration getConfig(const string& filepath) {
  ifstream input_file_stream(filepath);
  if (input_file_stream) {
    json j;
    input_file_stream >> j;
    return j.get<Configuration>();
  } else {
    return Configuration();
  }
}
} // namespace CoAP
