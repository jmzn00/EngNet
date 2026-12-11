#include "client_sample.h"
#include "net_message.h"
#include "net_server.h"

#include <cerrno>
#include <chrono>
#include <cstdio>
#include <poll.h>
#include <string>
#include <sys/poll.h>
#include <unistd.h>

int main() {
  ClientSample client;
  client.Connect("127.0.0.1", 60000);

  pollfd input{STDIN_FILENO, POLLIN, 0};
  std::string pending;

  while (client.IsConnected()) {

    if (!client.Incoming().empty()) {
      auto msg = client.Incoming().pop_front().msg;
      switch (msg.header.id) {
      case CustomMsgTypes::ServerAccept: {
        std::cout << "Server accepted connection\n";
      } break;
      case CustomMsgTypes::ServerPing: {
        auto timeNow = std::chrono::system_clock::now();
        std::chrono::system_clock::time_point timeThen;
        msg >> timeThen;
        std::cout << "Ping: "
                  << std::chrono::duration<double>(timeNow - timeThen).count()
                  << '\n';
      } break;
      case CustomMsgTypes::ServerMessage: {
        std::uint32_t clientID;
        msg >> clientID;
        std::cout << "Hello from [" << clientID << "]\n";
      } break;
      }
    }
    const int ready = ::poll(&input, 1, 0);
    if (ready < 0 && errno != EINTR) {
      std::perror("poll");
      break;
    }
    if (ready <= 0) {
      continue;
    }
    if (input.revents & (POLLERR | POLLNVAL)) {
      break;
    }
    if (!(input.revents & (POLLIN | POLLHUP))) {
      continue;
    }

    char buffer[1024];
    const auto count = ::read(STDIN_FILENO, buffer, sizeof(buffer));
    if (count == 0) {
      break;
    }
    if (count < 0) {
      if (errno == EINTR || errno == EAGAIN) {
        continue;
      }
      std::perror("read");
      break;
    }

    pending.append(buffer, static_cast<std::size_t>(count));
    for (auto end = pending.find('\n'); end != std::string::npos;
         end = pending.find('\n')) {
      const auto line = pending.substr(0, end);
      pending.erase(0, end + 1);

      if (line == "quit") {
        return 0;
      }
      if (line == "ping") {
        client.PingServer();
      }
      if (line == "msgall") {
        net::message<CustomMsgTypes> msg;
        msg.header.id = CustomMsgTypes::MessageAll;
        client.Send(msg);
      }
    }
  }
}
