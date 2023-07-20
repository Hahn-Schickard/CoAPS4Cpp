#ifndef __COAP_PLAIN_TEXT_HPP
#define __COAP_PLAIN_TEXT_HPP

#include "ContentFormatType.hpp"

#include <string>

namespace CoAP {
/**
 * @addtogroup CoAP_Content_Format
 * @{
 */

class PlainText : public ContentFormatType {
  std::string text_;

public:
  PlainText();
  PlainText(const std::vector<uint8_t>& bytestream);
  PlainText(const std::string& utf_8_string);

  std::string toString() const;
};

template <> PlainText decode(const PayloadPtr& payload);
template <> PayloadPtr encode(const PlainText& content);
/** @}*/
} // namespace CoAP
#endif //__COAP_PLAIN_TEXT_HPP