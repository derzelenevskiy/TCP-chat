#include "../include/send_frame.h"

#include <cstring>
#include <netinet/in.h>

#include "../include/send_all.h"

int send_frame(int sock_fd, const void* buf, size_t len) {
    uint32_t net_len_naya = htonl(len);

    int send = send_all(sock_fd, &net_len_naya, sizeof(uint32_t));
    if (send == -1) {
        return -1;
    }

    int send_buf = send_all(sock_fd, buf, len);
    if (send_buf == -1) {
        return -1;
    }
    return 0;
}