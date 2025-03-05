#include "MessageObjectType.hpp"
#include "OptionBuilder.hpp"

#include <string>

using namespace std;
namespace CoAP_Example {

MessageObjectType makeStdUpstreamRequest() {
  MessageObjectType request;
  request.method_type = CodeType::Put;
  request.options += build(OptionNumber::URI_Path, "Ping");

  return request;
}

MessageObjectType makeCancelableDownstreamRequest() {
  MessageObjectType request;
  request.method_type = CodeType::Fetch;
  request.options += build(OptionNumber::URI_Path, "Animals");
  request.options += build(OptionNumber::Max_Age, 1);

  return request;
}

MessageObjectType makeStdDownstreamRequest() {
  MessageObjectType request;
  request.method_type = CodeType::Get;

  return request;
}

MessageObjectType makeStdUpstreamResponse() {
  MessageObjectType response;
  response.method_type = CodeType::Content;
  response.options += build(OptionNumber::URI_Path, "Dog");
  response.options += build(OptionNumber::URI_Path, "Cat");

  return response;
}

MessageObjectType makeStdDownstreamResponse() {
  MessageObjectType response;
  response.method_type = CodeType::Created;
  response.options += build(OptionNumber::URI_Path, "Pong");

  return response;
}
} // namespace CoAP_Example