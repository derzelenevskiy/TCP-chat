#include "../include/recv_all.h"
#include <cerrno>

static int recv_all(const int sock_fd, char *buf, const size_t len) {
    size_t totalRecv = 0;
    while (totalRecv < len) {
        const ssize_t recv = ::recv(sock_fd, buf + totalRecv, len - totalRecv, 0);;
        if (recv == -1) {
            if (errno == EINTR) continue;
            return -1;
        }
        if (recv == 0) return 1;
        totalRecv += static_cast<size_t>(recv);
    }
    return 0;
}