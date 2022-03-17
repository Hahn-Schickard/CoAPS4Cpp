#include "MessageBuilder.hpp"
#include "OptionBuilder.hpp"

using namespace std;

namespace CoAP {

MessageBuilder::MessageBuilder(string address_ip, unsigned int address_port)
    : ip_(address_ip), port_(address_port) {}

void MessageBuilder::addToken() { token_ = make_shared<Token>(); }

void MessageBuilder::addToken(Token::TokenSize token_size) {
  token_ = make_shared<Token>(token_size);
}

void MessageBuilder::addToken(NonemptyTokenPtr token) { token_ = token.base(); }

void MessageBuilder::addToken(TokenPtr token) {
  addToken(NonemptyTokenPtr(token));
}

void MessageBuilder::addToken(vector<uint8_t> bytes) {
  token_ = make_shared<Token>(bytes);
}

void MessageBuilder::addHeader(NonemptyHeaderPtr header) {
  header_ = header.base();
}

void MessageBuilder::addHeader(HeaderPtr header) {
  addHeader(NonemptyHeaderPtr(header));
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

void MessageBuilder::addHeader(MessageType type, CodeType code_type,
                               Token::TokenSize token_size) {
  token_ = make_shared<Token>(token_size);
  header_ = make_shared<Header>(type, token_->size(), code_type);
}

void MessageBuilder::addHeader(MessageType type, CodeType code_type,
                               uint16_t message_id) {
  if (token_) {
    header_ = make_shared<Header>(type, token_->size(), code_type, message_id);
  } else {
    string error_msg = "Could not build a CoAP Message Header for " + ip_ +
                       ":" + to_string(port_) + " no token was assigned";
    throw runtime_error(error_msg);
  }
}

void MessageBuilder::addHeader(MessageType type, CodeType code_type,
                               uint16_t message_id,
                               Token::TokenSize token_size) {
  token_ = make_shared<Token>(token_size);
  header_ = make_shared<Header>(type, token_->size(), code_type, message_id);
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

void MessageBuilder::addOption(OptionNumber option, uint32_t value) {
  options_ += build(option, value);
}
void MessageBuilder::addOption(OptionNumber option, OptionPtr value) {
  options_ += build(option, value);
}

void MessageBuilder::addOption(OptionPtr value) { options_ += value; }

void MessageBuilder::resetOptions() { options_.clear(); }

void MessageBuilder::addPayload(NonemptyPayloadPtr payload) {
  payload_ = payload.base();
}

void MessageBuilder::addPayload(PayloadPtr payload) {
  addPayload(NonemptyPayloadPtr(payload));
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

  return result;
}
} // namespace CoAP