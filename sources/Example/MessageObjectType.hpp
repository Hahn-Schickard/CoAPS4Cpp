#ifndef __COAP_APPLICATION_UTILITY_MESSAGE_TYPE_HPP
#define __COAP_APPLICATION_UTILITY_MESSAGE_TYPE_HPP

#include "Message.hpp"

namespace CoAP_Example {
using namespace CoAP;

struct MessageObjectType {
  CodeType method_type;
  Options options;
  PayloadPtr payload;
};

MessageObjectType makeStdUpstreamRequest();
MessageObjectType makeStdDownstreamRequest();
MessageObjectType makeCancelableDownstreamRequest();
MessageObjectType makeStdUpstreamResponse();
MessageObjectType makeStdDownstreamResponse();

} // namespace CoAP_Example

#endif //__COAP_APPLICATION_UTILITY_MESSAGE_TYPE_HPP