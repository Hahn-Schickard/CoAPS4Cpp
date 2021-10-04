#include "CoRE_Link.hpp"
#include "../Utilities/StringSpliter.hpp"

#include <stdexcept>

using namespace std;

namespace CoAP {

CoRE_LinkTargetNotFound::CoRE_LinkTargetNotFound(string parsed_string)
    : runtime_error("CoRE Link Target was not found in string: " +
                    parsed_string) {}

CoRE_LinkTargetNotTerminated::CoRE_LinkTargetNotTerminated(string parsed_string)
    : runtime_error("CoRE Link Target was not properly terminated in string: " +
                    parsed_string) {}

CoRE_LinkAttributeNotTerminated::CoRE_LinkAttributeNotTerminated(
    string parsed_string)
    : runtime_error("CoRE Link Attribute Type is not terminated in string: " +
                    parsed_string) {}

CoRE_LinkAttribute::CoRE_LinkAttribute(string type, string value)
    : type_(type), value_(value) {}

CoRE_LinkAttribute &CoRE_LinkAttribute::operator+=(string value) {
  if (!value.empty()) {
    value_ += " " + value;
  }
  return *this;
}

size_t CoRE_LinkAttribute::hash() { return std::hash<string>{}(type_); }

string CoRE_LinkAttribute::type() { return type_; }

string CoRE_LinkAttribute::value() { return value_; }

string CoRE_LinkAttribute::encode() { return type_ + "=" + value_; }

string makeTarget(string utf_8_string) {
  size_t target_beginning = utf_8_string.find("<");
  size_t target_end = utf_8_string.find(">");
  if (target_beginning == string::npos) {
    throw CoRE_LinkTargetNotFound(utf_8_string);
  }
  if (target_end == string::npos) {
    throw CoRE_LinkTargetNotTerminated(utf_8_string);
  }
  // move past the "<" token and stop right before ">" token
  return utf_8_string.substr(target_beginning + 1, target_end - 1);
}

CoRE_Link::Attributes makeAttributes(string parsed_string) {
  vector<CoRE_LinkAttribute> result;
  auto attribute_beginning = parsed_string.find(";");
  if (attribute_beginning != string::npos) {
    // strip non attribute data
    auto buffer = parsed_string.substr(attribute_beginning + 1);
    while (!buffer.empty()) {
      auto attribute_type_end = buffer.find("=");
      if (attribute_type_end != string::npos) {
        auto attribute_type = buffer.substr(0, attribute_type_end);
        auto attribute_value_end = buffer.find(";", attribute_type_end);
        string attribute_value;
        if (attribute_value_end != string::npos) {
          attribute_value =
              buffer.substr(attribute_type_end + 1, attribute_value_end - 1);
          // strip parsed attribute
          buffer = buffer.substr(attribute_value_end);
        } else {
          attribute_value = buffer.substr(attribute_type_end + 1);
          buffer = "";
        }
        result.emplace_back(attribute_type, attribute_value);
      } else {
        throw CoRE_LinkAttributeNotTerminated(parsed_string);
      }
    }
  }
  return result;
}

CoRE_Link::CoRE_Link() {}

CoRE_Link::CoRE_Link(string utf_8_string)
    : target_(makeTarget(utf_8_string)),
      attributes_(makeAttributes(utf_8_string)) {}

CoRE_Link::CoRE_Link(std::string target, CoRE_Link::Attributes attributes)
    : target_(target), attributes_(attributes) {}

string CoRE_Link::getTarget() { return target_; }

CoRE_Link::Attributes CoRE_Link::getAttributes() { return attributes_; }

string CoRE_Link::encode() {
  string result;
  result += "<" + target_ + ">";
  for (auto attribute : attributes_) {
    result += ";" + attribute.encode();
  }
  return result;
}

vector<string> CoRE_Link::splitTarget(char delimiter) {
  return utility::split(getTarget(), delimiter);
}

CoRE_Links::CoRE_Links() : ContentFormatType(40) {}

CoRE_Links::CoRE_Links(string utf_8_string) : CoRE_Links() {
  vector<string> core_link_strings = utility::split(utf_8_string, ',');
  for (auto core_link_string : core_link_strings) {
    links_.emplace_back(core_link_string);
  }
}

CoRE_Links::CoRE_Links(CoRE_Links::Links links)
    : ContentFormatType(40), links_(links) {}

CoRE_Links &CoRE_Links::operator+=(CoRE_Link link) {
  links_.push_back(link);
  return *this;
}

CoRE_Links::Links CoRE_Links::getLinks() { return links_; }

string CoRE_Links::encode() {
  string result;
  for (auto link : links_) {
    result += link.encode() + ",";
  }
  // remove extra coma
  if (!result.empty()) {
    result.pop_back();
  }
  return result;
}

template <> CoRE_Links decode(PayloadPtr payload) {
  if (payload->getContentFormat()->getIndex() != 40) {
    throw WrongContentFormatTypeDecoder("CoRE Link",
                                        payload->getContentFormat());
  }
  auto buffer = payload->getBytes();
  return CoRE_Links(string(buffer.begin(), buffer.end()));
}

template <> PayloadPtr encode(CoRE_Links content) {
  string packed_links = content.encode();
  return make_shared<Payload>(
      content.getContentFormat()->getIndex(),
      vector<uint8_t>(packed_links.begin(), packed_links.end()));
}
} // namespace CoAP
