#ifndef __COAP_INBOX_WRAPPER_HPP
#define __COAP_INBOX_WRAPPER_HPP

#include "Message.hpp"
#include "Threadsafe_Containers/HashSet.hpp"

namespace CoAP {

using FIFOBuffer = Threadsafe::HashSet<Message>;
using FIFOBufferPtr = std::shared_ptr<FIFOBuffer>;

/**
 * @brief A wrapper for threadsafe FIFO hash set
 *
 */
class Inbox {
  FIFOBufferPtr buffer_;

public:
  Inbox(FIFOBufferPtr buffer);

  Inbox(const Inbox &other) = delete;
  Inbox &operator=(const Inbox &other) = delete;

  /**
   * @brief Returns the amount of entries inside of the Inbox.
   *
   * @return size_t
   */
  size_t size();

  /**
   * @brief Checks if Inbox is empty
   *
   * @return true
   * @return false
   */
  bool empty();

  /**
   * @brief Checks if Inbox contains a given element instance
   *
   * @param element
   * @return true
   * @return false
   */
  bool exists(Message element);

  /**
   * @brief Checks if Inbox contains a pointer to a fiven Element
   *
   * @param element
   * @return true
   * @return false
   */
  bool exists(std::shared_ptr<Message> element);

  /**
   * @brief Returns the first element (first to be pushed into the inbox) in the
   * inbox, if there are none, returns an empty ptr
   *
   * @return std::shared_ptr<Message>
   */
  std::shared_ptr<Message> front();

  /**
   * @brief Returns the first element (first to be pushed into the inbox) in the
   * inbocks, blocks if there is no data and unblocks once there is something to
   * return
   *
   * @return std::shared_ptr<Message>
   */
  std::shared_ptr<Message> wait_for_front();

  /**
   * @brief Returns the first element (first to be pushed into the inbox) in the
   * inbox, if there are none, returns an empty ptr
   *
   * @return std::shared_ptr<Message>
   */
  void front(std::shared_ptr<Message> &buffer);

  /**
   * @brief Returns the first element (first to be pushed into the inbox) in the
   * inbocks, blocks if there is no data and unblocks once there is something to
   * return
   *
   * @return std::shared_ptr<Message>
   */
  void wait_for_front(std::shared_ptr<Message> &buffer);

  /**
   * @brief Removes a given entry from the Inbox and returns true if it exists,
   * otherwise returns false
   *
   * @param entry
   * @return true
   * @return false
   */
  bool pop(std::shared_ptr<Message> entry);
};

} // namespace CoAP

#endif //__COAP_INBOX_WRAPPER_HPP