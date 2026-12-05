#ifndef TCP_CHAT_CLIENT_SESSION_H
#define TCP_CHAT_CLIENT_SESSION_H

#include "blockingQueue.h"
#include "protocol.h"
#include <functional>
#include <string>
#include <cstdint>

enum class ClientState {
    CreateRequest,
    WaitResponse,
    ReadResponse,
    HandleError,
    Stopped
};

class ClientSession {
public:
    ClientSession(std::string server_ip, uint16_t port, blockingQueue<Message>& request_queue, std::function<void(const Message&)> callback);
    void run();

private:
    std::string server_ip_;
    uint16_t port_ = 0;
    blockingQueue<Message>& request_queue_;
    std::function<void(const Message&)> callback_;

    const int timeout_ms_ = 3000;
    const int max_reconnections_ = 5;

    ClientState state_ = ClientState::CreateRequest;
    int sock_fd_ = -1;
    MessageType last_req_type_;
    int retry_count_ = 0;

    void close_socket();
    int connect_to_server();
    bool wait_for_response() const;
    static bool is_expected_response(MessageType req, MessageType resp) ;
};

#endif // TCP_CHAT_CLIENT_SESSION_H
