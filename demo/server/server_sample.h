#ifndef SERVER_SAMPLE_H
#define SERVER_SAMPLE_H

#include "net_message.h"
#include "net_server.h"
#include <cstdint>

enum class CustomMsgTypes : std::uint32_t {
  ServerAccept,
  ServerDeny,
  ServerPing,
  MessageAll,
  ServerMessage
};

class CustomServer : public net::server_interface<CustomMsgTypes> {
public:
  CustomServer(std::uint16_t nPort)
      : net::server_interface<CustomMsgTypes>(nPort) {}

protected:
  virtual bool
  OnClientConnect(std::shared_ptr<net::connection<CustomMsgTypes>> client) {
    return true;
  }
  virtual void
  OnClientValidated(std::shared_ptr<net::connection<CustomMsgTypes>> client) {
    net::message<CustomMsgTypes> msg;
    msg.header.id = CustomMsgTypes::ServerAccept;

    client->Send(msg);
  }
  virtual void
  OnClientDisconnect(std::shared_ptr<net::connection<CustomMsgTypes>> client) {
    std::cout << "Removing client [" << client->GetID() << "]\n";
  }
  virtual void
  OnMessage(std::shared_ptr<net::connection<CustomMsgTypes>> client,
            net::message<CustomMsgTypes> &msg) {
    switch (msg.header.id) {
    case CustomMsgTypes::ServerPing: {
      std::cout << '[' << client->GetID() << "]: SERVER PING\n";

      client->Send(msg);
    } break;
    case CustomMsgTypes::MessageAll: {
      std::cout << '[' << client->GetID() << "]: Message All\n";
      net::message<CustomMsgTypes> msg;
      msg.header.id = CustomMsgTypes::ServerMessage;
      msg << client->GetID();
      MessageAllClients(msg, client);
    } break;
    }
  }
};

#endif
