#ifndef NET_SERVER_H
#define NET_SERVER_H

#include "net_connection.h"
#include "net_message.h"
#include "net_tsqueue.h"

#include <asio.hpp>
#include <cstdint>
#include <deque>
#include <iostream>
#include <memory>
#include <thread>

namespace net {
template <typename T> class server_interface {
public:
  server_interface(std::uint16_t port)
      : m_asioAcceptor(m_asioContext,
                       asio::ip::tcp::endpoint(asio::ip::tcp::v4(), port)) {}

  virtual ~server_interface() { Stop(); }
  bool Start() {
    try {
      WaitForClientConnection();
      m_threadContext = std::thread([this]() { m_asioContext.run(); });
    } catch (std::exception &e) {
      std::cerr << "[SERVER] EXCEPTION: " << e.what() << '\n';
      return false;
    }

    std::cout << "[SERVER] STARTED\n";
    return true;
  }
  void Stop() {
    m_asioContext.stop();

    if (m_threadContext.joinable()) {
      m_threadContext.join();
    }
    std::cout << "[SERVER] STOPPED\n";
  }
  // ASYNC
  void WaitForClientConnection() {
    m_asioAcceptor.async_accept([this](std::error_code ec,
                                       asio::ip::tcp::socket socket) {
      if (!ec) {
        std::cout << "[SERVER] NEW CONNECTION: " << socket.remote_endpoint()
                  << '\n';

        std::shared_ptr<connection<T>> newconn =
            std::make_shared<connection<T>>(connection<T>::owner::server,
                                            m_asioContext, std::move(socket),
                                            m_qMessagesIn);

        if (OnClientConnect(newconn)) {
          m_deqConnections.push_back(std::move(newconn));
          m_deqConnections.back()->ConnectToClient(this, nIDCounter++);
          std::cout << '[' << m_deqConnections.back()->GetID()
                    << "] CONNECTION APPROVED\n";

        } else {
          std::cout << "[-----] CONNECTION DENIED\n";
        }

      } else {
        std::cout << "[SERVER] NEW CONNECTION ERROR: " << ec.message() << '\n';
      }

      WaitForClientConnection();
    });
  }
  void MessageClient(std::shared_ptr<connection<T>> client,
                     const message<T> &msg) {}
  void
  MessageAllClients(const message<T> &msg,
                    std::shared_ptr<connection<T>> pIgnoreClient = nullptr) {
    bool bInvalidClientExists = false;

    for (auto &client : m_deqConnections) {
      if (client && client->IsConnected()) {
        if (client != pIgnoreClient) {
          client->Send(msg);
        }
      } else {
        OnClientDisconnect(client);
        client.reset();
      }
    }
    if (bInvalidClientExists) {
      m_deqConnections.erase(std::remove(m_deqConnections.begin(),
                                         m_deqConnections.end(), nullptr),
                             m_deqConnections.end());
    }
  }
  void Update(std::size_t nMaxMessages = -1, bool bWait = false) {
    if (bWait) {
      m_qMessagesIn.wait();
    }

    std::size_t nMessageCount = 0;
    while (nMessageCount < nMaxMessages && !m_qMessagesIn.empty()) {
      auto msg = m_qMessagesIn.pop_front();

      OnMessage(msg.remote, msg.msg);

      nMessageCount++;
    }
  }
  virtual void OnClientValidated(std::shared_ptr<connection<T>> client) {}

protected:
  virtual bool OnClientConnect(std::shared_ptr<connection<T>> client) {
    return false;
  }
  virtual void OnClientDisconnect(std::shared_ptr<connection<T>> client) {}
  virtual void OnMessage(std::shared_ptr<connection<T>> client,
                         message<T> &msg) {
    if (client && client->IsConnected()) {
      client->Send(msg);
    } else {
      OnClientDisconnect(client);
      client.reset();
      m_deqConnections.erase(
          std::remove(m_deqConnections.begin(), m_deqConnections.end(), client),
          m_deqConnections.end());
    }
  }
  tsqueue<owned_message<T>> m_qMessagesIn;
  std::deque<std::shared_ptr<connection<T>>> m_deqConnections;

  asio::io_context m_asioContext;
  std::thread m_threadContext;

  asio::ip::tcp::acceptor m_asioAcceptor;

  std::uint32_t nIDCounter = 10000;
};
} // namespace net
#endif
