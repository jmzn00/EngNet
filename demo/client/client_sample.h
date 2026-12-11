#ifndef CLIENT_SAMPLE_H
#define CLIENT_SAMPLE_H

#include "net_client.h"

#include <chrono>
#include <cstdint>

enum class CustomMsgTypes : std::uint32_t {
  ServerAccept,
  ServerDeny,
  ServerPing,
  MessageAll,
  ServerMessage
};

class ClientSample : public net::client_interface<CustomMsgTypes> {
public:
  void PingServer() {
    net::message<CustomMsgTypes> msg;
    msg.header.id = CustomMsgTypes::ServerPing;

    auto timeNow = std::chrono::system_clock::now();

    msg << timeNow;
    Send(msg);
  }
};
#endif
