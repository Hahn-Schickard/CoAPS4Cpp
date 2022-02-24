#ifndef __COAP_CORE_LINK_HPP
#define __COAP_CORE_LINK_HPP

#include "ContentFormatType.hpp"

#include <string>
#include <unordered_map>

namespace CoAP {
/**
 * @addtogroup CoAP_Content_Format
 * @{
 */

struct CoRE_LinkTargetNotFound : public std::runtime_error {
  CoRE_LinkTargetNotFound(std::string parsed_string);
};

struct CoRE_LinkTargetNotTerminated : public std::runtime_error {
  CoRE_LinkTargetNotTerminated(std::string parsed_string);
};

struct CoRE_LinkAttributeNotTerminated : public std::runtime_error {
  CoRE_LinkAttributeNotTerminated(std::string parsed_string);
};

/**
 * @brief A generic structure that contain attribute type-value pair without
 * strictly defining a given type.
 *
 */
struct CoRE_LinkAttribute {

  CoRE_LinkAttribute(std::string type, std::string value);

  /**
   * @brief Appends a given string to the current attribute value. Appended
   * values are seperated by a white space. If a given value is empty, nothing
   * is appended
   *
   * @param value
   * @return CoRE_LinkAttribute&
   */
  CoRE_LinkAttribute &operator+=(std::string value);

  /**
   * @brief Returns the attribute type
   *
   * @return std::string
   */
  std::string type();

  /**
   * @brief Returns the current value of the attribute
   *
   * @return std::string
   */
  std::string value();

  /**
   * @brief Encodes the type-value to CoRE Link Format as specified by RFC 6690
   *
   * @return std::string
   */
  std::string encode();

  /**
   * @brief Hash value of the Attribute name
   *
   * @return size_t
   */
  size_t hash();

private:
  std::string type_;
  std::string value_;
};

struct CoRE_Link {
  using Attributes = std::vector<CoRE_LinkAttribute>;

  /**
   * @brief Creates an empty CoRE Link resource
   *
   */
  CoRE_Link();
  /**
   * @brief Creates a CoRE Link resource based on a UTF8 String
   *
   * @param utf_8_string
   */
  CoRE_Link(std::string utf_8_string);

  /**
   * @brief Creates a CoRE Link with specifcied target and attributes
   *
   * @param target
   * @param attributes
   */
  CoRE_Link(std::string target, CoRE_Link::Attributes attributes);

  std::string getTarget();
  Attributes getAttributes();
  std::string encode();

  std::vector<std::string> splitTarget(char delimiter);

private:
  std::string target_;
  Attributes attributes_;
};

struct CoRE_Links : public ContentFormatType {
  using Links = std::vector<CoRE_Link>;

  CoRE_Links();
  CoRE_Links(std::string utf_8_string);
  CoRE_Links(CoRE_Links::Links links);

  CoRE_Links &operator+=(CoRE_Link link);

  Links getLinks();
  std::string encode();

private:
  Links links_;
};

template <> CoRE_Links decode(PayloadPtr payload);
template <> PayloadPtr encode(CoRE_Links content);
/** @}*/
} // namespace CoAP
#endif //__COAP_CORE_LINK_HPP