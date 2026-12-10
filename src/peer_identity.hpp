#pragma once

#include <pwd.h>
#include <sys/socket.h>

#include <string_view>

namespace onekvm_mcp {

inline bool PeerIsAccount(int fd, const passwd *account,
                          std::string_view dedicated_comment = {}) {
  if (account == nullptr || account->pw_uid == 0)
    return false;
  if (!dedicated_comment.empty() &&
      (account->pw_uid != account->pw_gid || account->pw_gecos == nullptr ||
       dedicated_comment != account->pw_gecos))
    return false;

  ucred credentials{};
  socklen_t length = sizeof(credentials);
  return getsockopt(fd, SOL_SOCKET, SO_PEERCRED, &credentials, &length) == 0 &&
         length == sizeof(credentials) && credentials.uid == account->pw_uid;
}

} // namespace onekvm_mcp
