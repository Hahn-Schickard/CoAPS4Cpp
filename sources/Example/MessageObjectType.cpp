#include "MessageObjectType.hpp"
#include "OptionBuilder.hpp"

#include <string>

using namespace std;
namespace CoAP_Example {

MessageObjectType makeStdUpstreamRequest() {
  MessageObjectType request;
  request.method_type = CodeType::PUT;
  request.options += build(OptionNumber::URI_PATH, "Ping");

  return request;
}

MessageObjectType makeCancelableDownstreamRequest() {
  MessageObjectType request;
  request.method_type = CodeType::FETCH;
  request.options += build(OptionNumber::URI_PATH, "Animals");
  request.options += build(OptionNumber::MAX_AGE, 1);

  return request;
}

MessageObjectType makeStdDownstreamRequest() {
  MessageObjectType request;
  request.method_type = CodeType::GET;

  return request;
}

MessageObjectType makeStdUpstreamResponse() {
  MessageObjectType response;
  response.method_type = CodeType::CONTENT;
  response.options += build(OptionNumber::URI_PATH, "Dog");
  response.options += build(OptionNumber::URI_PATH, "Cat");

  return response;
}

MessageObjectType makeStdDownstreamResponse() {
  MessageObjectType response;
  response.method_type = CodeType::CREATED;
  response.options += build(OptionNumber::URI_PATH, "Pong");

  return response;
}
} // namespace CoAP_Example