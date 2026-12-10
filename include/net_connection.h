#ifndef NET_CONNECTION_H
#define NET_CONNECTION_H

#include "eng/network/net_message.h"
#include "eng/network/net_tsqueue.h"
#include <asio.hpp>
#include <memory>

namespace eng {
namespace net {
template <typename T>
class connection : public std::enable_shared_from_this<connection<T>> {
public:
  connection() {}

  virtual ~connection() {}

  bool ConnectToServer();
  bool Disconnect();
  bool IsConnected() const;

  bool Send(const message<T> &msg);

protected:
  asio::ip::tcp::socket m_socket;
  asio::io_context &m_asioContext;
  tsqueue<message<T>> m_qMessagesOut;
  tsqueue<owned_message<T>> &m_qMessagesIn;
};
} // namespace net
} // namespace eng
#endif
