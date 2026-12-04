
#ifndef TCP_CHAT_SEND_FRAME_H
#define TCP_CHAT_SEND_FRAME_H
#include <cstddef>
int send_frame(int sock_fd, const void* buf, std::size_t len);
#endif //TCP_CHAT_SEND_FRAME_H
