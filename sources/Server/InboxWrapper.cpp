#include "InboxWrapper.hpp"

using namespace std;
using namespace Threadsafe;

namespace CoAP {

Inbox::Inbox(FIFOBufferPtr buffer) : buffer_(buffer) {}

size_t Inbox::size() { return buffer_->size(); }

bool Inbox::empty() { return buffer_->empty(); }

bool Inbox::exists(Message element) { return buffer_->exists(element); }

bool Inbox::exists(std::shared_ptr<Message> element) {
  return buffer_->exists(element);
}

std::shared_ptr<Message> Inbox::front() { return buffer_->front(); }

std::shared_ptr<Message> Inbox::wait_for_front() {
  return buffer_->wait_for_front();
}

void Inbox::front(std::shared_ptr<Message> &buffer) {
  return buffer_->front(buffer);
}

void Inbox::wait_for_front(std::shared_ptr<Message> &buffer) {
  return buffer_->wait_for_front(buffer);
}

bool Inbox::pop(std::shared_ptr<Message> entry) { return buffer_->pop(entry); }

} // namespace CoAP