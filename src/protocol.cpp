#include "protocol.h"
#include <vector>
#include "send_frame.h"
#include "recv_frame.h"

int send_message(const int sock_fd, const Message& message) {
    std::string buf;
    buf.push_back(static_cast<char>(message.type));
    buf += message.data;
    return send_frame(sock_fd, buf.data(), buf.size());
}
int recv_message(const int sock_fd, Message& out_message) {
    std::vector<char> buf(8192);
    const int frame_len = recv_frame(sock_fd, buf.data(), buf.size());
    if (frame_len <= 0) {
        return -1;
    }
    if (frame_len < 1) {
        return -1;
    }
    out_message.type = static_cast<MessageType>(buf[0]);
    out_message.data = std::string(buf.data() + 1, frame_len - 1);
    return 0;
}