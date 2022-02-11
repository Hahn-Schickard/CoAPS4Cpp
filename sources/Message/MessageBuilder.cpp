#include "MessageBuilder.hpp"
#include "OptionBuilder.hpp"

using namespace std;

namespace CoAP {

MessageBuilder::MessageBuilder(string address_ip, unsigned int address_port)
    : ip_(address_ip), port_(address_port) {}

void MessageBuilder::addToken(NonemptyTokenPtr token) {
  token_ = make_shared<Token>(*token);
}

void MessageBuilder::addToken(vector<uint8_t> bytes, bool set_byte_order) {
  token_ = make_shared<Token>(bytes, set_byte_order);
}

void MessageBuilder::addHeader(NonemptyHeaderPtr header) {
  header_ = make_shared<Header>(*header);
}

void MessageBuilder::addHeader(MessageType type, CodeType code_type) {
  if (token_) {
    header_ = make_shared<Header>(type, token_->size(), code_type);
  } else {
    string error_msg = "Could not build a CoAP Message Header for " + ip_ +
                       ":" + to_string(port_) + " no token was assigned";
    throw runtime_error(error_msg);
  }
}

void MessageBuilder::addHeader(MessageType type, uint8_t token_length,
                               CodeType code_type) {
  header_ = make_shared<Header>(type, token_length, code_type);
}

void MessageBuilder::addHeader(MessageType type, uint8_t token_length,
                               CodeType code_type, uint16_t message_id) {
  header_ = make_shared<Header>(type, token_length, code_type, message_id);
}

void MessageBuilder::addOptions(Options options) {
  options_.insert(options.begin(), options.end());
}

void MessageBuilder::addOption(OptionNumber option, string value) {
  options_ += build(option, value);
}

void MessageBuilder::addOption(OptionNumber option, uint16_t value) {
  options_ += build(option, value);
}

void MessageBuilder::addOption(OptionNumber option, uint64_t value) {
  options_ += build(option, value);
}
void MessageBuilder::addOption(OptionNumber option, OptionPtr value) {
  options_ += build(option, value);
}

void MessageBuilder::resetOptions() { options_.clear(); }

void MessageBuilder::addPayload(NonemptyPayloadPtr payload) {
  payload_ = make_shared<Payload>(*payload);
}

void MessageBuilder::addPayload(uint16_t format_type_index,
                                vector<uint8_t> bytes, bool set_byte_order) {
  payload_ = make_shared<Payload>(format_type_index, bytes, set_byte_order);
}

void MessageBuilder::addPayload(ContentFormatPtr content_format,
                                vector<uint8_t> bytes, bool set_byte_order) {
  payload_ = make_shared<Payload>(content_format, bytes, set_byte_order);
}

MessagePtr MessageBuilder::getResult() {
  if (!token_) {
    token_ = make_shared<Token>();
  }
  if (!header_) {
    string error_msg = "Could not build a CoAP Message for " + ip_ + ":" +
                       to_string(port_) + " no header was assigned";
    throw runtime_error(error_msg);
  }
  auto result =
      make_shared<Message>(ip_, port_, token_, header_, options_, payload_);

  ip_.erase();
  port_ = 0;
  token_.reset();
  header_.reset();
  resetOptions();
  payload_.reset();

  return move(result);
}
} // namespace CoAP