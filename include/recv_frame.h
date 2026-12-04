

#ifndef TCP_CHAT_RECV_FRAME_H
#define TCP_CHAT_RECV_FRAME_H
#include <cstddef>

static int recv_frame(int sock_fd, char* buf, std::size_t buf_size);
#endif //TCP_CHAT_RECV_FRAME_H
