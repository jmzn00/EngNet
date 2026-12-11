#include "server_sample.h"

int main() {
  CustomServer server(60000);
  server.Start();

  while (true) {
    server.Update(-1, true);
  }
  return 0;
}
