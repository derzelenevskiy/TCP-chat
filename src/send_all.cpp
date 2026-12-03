#include "../include/send_all.h"
#include <cerrno>

static int send_all(const int sock_fd, const void *buf, const size_t len) {
    const auto ptr = static_cast<const char*>(buf);
    size_t totalSent = 0;
    while (totalSent < len) {
        const ssize_t sent = ::send(sock_fd, ptr + totalSent, len - totalSent, MSG_NOSIGNAL);
        if (sent == -1) {
            if (errno == EINTR) continue;
            return -1;
        }
        totalSent += static_cast<size_t>(sent);
    }
    return 0;
}
