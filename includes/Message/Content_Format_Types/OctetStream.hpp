#ifndef __COAP_OCTET_STREAM_HPP
#define __COAP_OCTET_STREAM_HPP

#include "ContentFormatType.hpp"

#include <string>

namespace CoAP {
/**
 * @addtogroup CoAP_Content_Format
 * @{
 */

/**
 * @brief A Simple wrapper for Octet Stream
 *
 */
class OctetStream : public ContentFormatType {
  std::vector<uint8_t> bytes_;

public:
  OctetStream();
  OctetStream(const std::vector<uint8_t>& bytestream);

  std::vector<uint8_t> getValue() const;
};

template <> OctetStream decode(const PayloadPtr& payload);
template <> PayloadPtr encode(const OctetStream& content);
/** @}*/
} // namespace CoAP
#endif //__COAP_OCTET_STREAM_HPP