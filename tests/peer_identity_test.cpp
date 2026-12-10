#include "peer_identity.hpp"

#include <unistd.h>

#include <iostream>
#include <stdexcept>

void Require(bool ok, const char *message) {
  if (!ok)
    throw std::runtime_error(message);
}

int main() try {
  int sockets[2];
  Require(socketpair(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0, sockets) == 0,
          "create socket pair");

  const uid_t uid = geteuid();
  constexpr char comment[] = "OneKVM extension mcp";
  char gecos[] = "OneKVM extension mcp";
  passwd account{};
  account.pw_uid = uid;
  account.pw_gid = uid;
  account.pw_gecos = gecos;
  Require(onekvm_mcp::PeerIsAccount(sockets[0], &account, comment) == (uid != 0),
          "accept the matching non-root UID");
  Require(!onekvm_mcp::PeerIsAccount(sockets[0], &account, "OneKVM extension cloud"),
          "reject the wrong account description");
  Require(!onekvm_mcp::PeerIsAccount(sockets[0], nullptr, comment),
          "reject a missing account");
  account.pw_gid = uid == 698 ? 697 : 698;
  Require(!onekvm_mcp::PeerIsAccount(sockets[0], &account, comment),
          "reject an account without a matching primary GID");
  account.pw_uid = account.pw_gid;
  Require(!onekvm_mcp::PeerIsAccount(sockets[0], &account, comment),
          "reject an unexpected peer UID");
  Require(!onekvm_mcp::PeerIsAccount(-1, &account, comment),
          "reject a connection without peer credentials");
  close(sockets[0]);
  close(sockets[1]);
  return 0;
} catch (const std::exception &error) {
  std::cerr << error.what() << '\n';
  return 1;
}
