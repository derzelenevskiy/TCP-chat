#include "../include/recv_frame.h"
#include <netinet/in.h>
#include "../include/recv_all.h"

int recv_frame(int sock_fd, char* buf, size_t buf_size) {
    uint32_t net_len = 0;
    int recv_len = recv_all(sock_fd, &net_len, sizeof(uint32_t));

    if (recv_len == -1) {
        return -1;
    }

    uint32_t host_len = ntohl(net_len);
    if (host_len == 0 || host_len >= buf_size) {
        return -1;
    }

    int recv_data = recv_all(sock_fd, buf, host_len);

    if (recv_data == -1) {
        return -1;
    }

    buf[host_len] = '\0';
    return static_cast<int>(host_len);
}