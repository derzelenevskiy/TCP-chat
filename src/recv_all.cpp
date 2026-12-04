#include "../include/recv_all.h"
#include <cerrno>

int recv_all(int sock_fd, void *buf, size_t len) {
    auto ptr = static_cast<char*>(buf);
    size_t totalRecv = 0;
    while (totalRecv < len) {
        ssize_t received = recv(sock_fd, ptr + totalRecv, len - totalRecv, 0);
        if (received == -1) {
            if (errno == EINTR) continue;
            return -1;
        }
        if (received == 0) return -1;
        totalRecv += received;
    }
    return 0;
}