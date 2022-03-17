#include "MessageBuilder.hpp"
#include "OptionBuilder.hpp"

using namespace std;

namespace CoAP {

MessageBuilder::MessageBuilder(string address_ip, unsigned int address_port)
    : ip_(address_ip), port_(address_port) {}

MessageBuilder::NonemptyTokenPtr MessageBuilder::addToken() {
  token_ = make_shared<Token>();
  return NonemptyTokenPtr(token_);
}

MessageBuilder::NonemptyTokenPtr
MessageBuilder::addToken(Token::TokenSize token_size) {
  token_ = make_shared<Token>(token_size);
  return NonemptyTokenPtr(token_);
}

void MessageBuilder::addToken(NonemptyTokenPtr token) { token_ = token.base(); }

void MessageBuilder::addToken(TokenPtr token) {
  addToken(NonemptyTokenPtr(token));
}

MessageBuilder::NonemptyTokenPtr
MessageBuilder::addToken(vector<uint8_t> bytes) {
  token_ = make_shared<Token>(bytes);
  return NonemptyTokenPtr(token_);
}

void MessageBuilder::addHeader(NonemptyHeaderPtr header) {
  header_ = header.base();
}

void MessageBuilder::addHeader(HeaderPtr header) {
  addHeader(NonemptyHeaderPtr(header));
}

MessageBuilder::NonemptyHeaderPtr
MessageBuilder::addHeader(MessageType type, CodeType code_type) {
  if (token_) {
    header_ = make_shared<Header>(type, token_->size(), code_type);
    return NonemptyHeaderPtr(header_);
  } else {
    string error_msg = "Could not build a CoAP Message Header for " + ip_ +
                       ":" + to_string(port_) + " no token was assigned";
    throw runtime_error(error_msg);
  }
}

MessageBuilder::NonemptyHeaderPtr
MessageBuilder::addHeader(MessageType type, CodeType code_type,
                          Token::TokenSize token_size) {
  token_ = make_shared<Token>(token_size);
  header_ = make_shared<Header>(type, token_->size(), code_type);
  return NonemptyHeaderPtr(header_);
}

MessageBuilder::NonemptyHeaderPtr
MessageBuilder::addHeader(MessageType type, CodeType code_type,
                          uint16_t message_id) {
  if (token_) {
    header_ = make_shared<Header>(type, token_->size(), code_type, message_id);
    return NonemptyHeaderPtr(header_);
  } else {
    string error_msg = "Could not build a CoAP Message Header for " + ip_ +
                       ":" + to_string(port_) + " no token was assigned";
    throw runtime_error(error_msg);
  }
}

MessageBuilder::NonemptyHeaderPtr
MessageBuilder::addHeader(MessageType type, CodeType code_type,
                          uint16_t message_id, Token::TokenSize token_size) {
  token_ = make_shared<Token>(token_size);
  header_ = make_shared<Header>(type, token_->size(), code_type, message_id);
  return NonemptyHeaderPtr(header_);
}

void MessageBuilder::addOptions(Options options) {
  options_.insert(options.begin(), options.end());
}

OptionPtr MessageBuilder::addOption(OptionNumber option_number, string value) {
  auto option = build(option_number, value);
  options_ += option;
  return option;
}

OptionPtr MessageBuilder::addOption(OptionNumber option_number,
                                    uint16_t value) {
  auto option = build(option_number, value);
  options_ += option;
  return option;
}

OptionPtr MessageBuilder::addOption(OptionNumber option_number,
                                    uint32_t value) {
  auto option = build(option_number, value);
  options_ += option;
  return option;
}

OptionPtr MessageBuilder::addOption(OptionNumber option_number,
                                    OptionPtr value) {
  auto option = build(option_number, value);
  options_ += option;
  return option;
}

void MessageBuilder::addOption(OptionPtr value) { options_ += value; }

void MessageBuilder::resetOptions() { options_.clear(); }

void MessageBuilder::addPayload(NonemptyPayloadPtr payload) {
  payload_ = payload.base();
}

void MessageBuilder::addPayload(PayloadPtr payload) {
  addPayload(NonemptyPayloadPtr(payload));
}

MessageBuilder::NonemptyPayloadPtr
MessageBuilder::addPayload(uint16_t format_type_index, vector<uint8_t> bytes,
                           bool set_byte_order) {
  payload_ = make_shared<Payload>(format_type_index, bytes, set_byte_order);
  return NonemptyPayloadPtr(payload_);
}

MessageBuilder::NonemptyPayloadPtr
MessageBuilder::addPayload(ContentFormatPtr content_format,
                           vector<uint8_t> bytes, bool set_byte_order) {
  payload_ = make_shared<Payload>(content_format, bytes, set_byte_order);
  return NonemptyPayloadPtr(payload_);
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

  return result;
}
} // namespace CoAP