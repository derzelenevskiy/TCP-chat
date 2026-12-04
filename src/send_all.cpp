#include "../include/send_all.h"
#include <cerrno>

int send_all(int sock_fd, const void *buf, size_t len) {
    auto ptr = static_cast<const char*>(buf);
    size_t totalSent = 0;
    while (totalSent < len) {
        ssize_t sent = send(sock_fd, ptr + totalSent, len - totalSent, MSG_NOSIGNAL);
        if (sent == -1) {
            if (errno == EINTR) continue;
            return -1;
        }
        totalSent += sent;
    }
    return 0;
}
