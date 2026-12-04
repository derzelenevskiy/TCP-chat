#include "../include/recv_frame.h"
#include <netinet/in.h>
#include "../include/recv_all.h"

int recv_frame(const int sock_fd, char* buf, const size_t buf_size) {
    uint32_t net_len = 0;
    if (const int recv = recv_all(sock_fd, reinterpret_cast<char*>(&net_len), sizeof(uint32_t)); recv == -1) {
        return -1;
    }
    const uint32_t host_len = ntohl(net_len);
    if (host_len == 0 || host_len >= buf_size) {
        return -1;
    }
    if (const int recv = recv_all(sock_fd, buf, host_len); recv == -1) {
        return -1;
    }
    buf[host_len] = '\0';
    return static_cast<int>(host_len);
}