#ifndef TCP_CHAT_PROTOCOL_H
#define TCP_CHAT_PROTOCOL_H
#include <cstdint>
#include <string>
enum class MessageType : uint8_t {
    Ping = 1,
    Pong = 2,
    Message = 3,
    Success = 4,
    History = 5,
    Error = 6
};
struct Message {
    MessageType type;
    std::string data;
};

int send_message(int sock_fd, const Message& message);
int recv_message(int sock_fd, Message& out_message);
#endif //TCP_CHAT_PROTOCOL_H
