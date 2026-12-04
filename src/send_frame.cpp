#include "../include/send_frame.h"

#include <cstring>
#include <netinet/in.h>

#include "../include/send_all.h"

int send_frame(const int sock_fd, const void* buf, const size_t len) {
    const uint32_t net_len_naya = htonl(len);
    if (const int send = send_all(sock_fd, &net_len_naya, sizeof(uint32_t)); send == -1) {
        return -1;
    }
    if (const int send_buf = send_all(sock_fd, buf, len); send_buf == -1) {
        return -1;
    }
    return 0;
}
