#pragma once
#include <cstdint>
#include <string>
enum class MessageType : uint8_t {
    Ping,
    Pong,
    Message,
    Success,
    GetHistory,
    HistoryResponse,
    Error,
    ClearHistory,
    ClearHistoryResponse,
};
struct Message {
    MessageType type;
    std::string data;
};

int send_message(int sock_fd, const Message& message);
int recv_message(int sock_fd, Message& out_message);