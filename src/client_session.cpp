#include "../include/client_session.h"

#include <arpa/inet.h>
#include <cerrno>
#include <chrono>
#include <cstring>
#include <iostream>
#include <poll.h>
#include <sys/socket.h>
#include <thread>
#include <unistd.h>
#include <utility>

ClientSession::ClientSession(std::string server_ip, const uint16_t port, blockingQueue<Message>& request_queue, std::function<void(const Message&)> callback)
    : server_ip_(std::move(server_ip)),
      port_(port),
      request_queue_(request_queue),
      callback_(std::move(callback)) {}
void ClientSession::close_socket() {
    if (sock_fd_ != -1) {
        close(sock_fd_);
        sock_fd_ = -1;
    }
}
int ClientSession::connect_to_server() {
    const int tmp = socket(AF_INET, SOCK_STREAM, 0);
    if (tmp == -1) {
        std::cerr << "socket error: " << strerror(errno) << "\n";
        return -1;
    }
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port_);
    if (inet_pton(AF_INET, server_ip_.c_str(), &addr.sin_addr) != 1) {
        close(tmp);
        return -1;
    }
    if (connect(tmp, reinterpret_cast<const sockaddr*>(&addr), sizeof(addr)) != 0) {
        std::cerr << "connect error: " << strerror(errno) << "\n";
        close(tmp);
        return -1;
    }
    sock_fd_ = tmp;
    return 0;
}
bool ClientSession::wait_for_response() const {
    pollfd pfd{};
    pfd.fd = sock_fd_;
    pfd.events = POLLIN;
    pfd.revents = 0;

    int res;
    do {
        res = poll(&pfd, 1, timeout_ms_);
    } while (res == -1 && errno == EINTR);

    if (res <= 0 || (pfd.revents & (POLLERR | POLLHUP | POLLNVAL))) {
        return false;
    }
    return (pfd.revents & POLLIN) != 0;
}

bool ClientSession::is_expected_response(const MessageType req, const MessageType resp) {
    if (resp == MessageType::Error) return true;
    switch (req) {
        case MessageType::Ping:        return resp == MessageType::Pong;
        case MessageType::Message: return resp == MessageType::Success;
        case MessageType::GetHistory:  return resp == MessageType::HistoryResponse;
        case MessageType::ClearHistory: return resp == MessageType::ClearHistoryResponse;
        default:                       return false;
    }
}

void ClientSession::run() {
    while (state_ != ClientState::Stopped) {
        switch (state_) {
            case ClientState::CreateRequest: {
                if (sock_fd_ == -1 && connect_to_server() == -1) {
                    state_ = ClientState::HandleError;
                    break;
                }
                Message req;
                if (!request_queue_.pop(req)) {
                    state_ = ClientState::Stopped;
                    break;
                }
                if (send_message(sock_fd_, req) != 0) {
                    state_ = ClientState::HandleError;
                    break;
                }
                last_req_type_ = req.type;
                state_ = ClientState::WaitResponse;
                break;
            }
            case ClientState::WaitResponse: {
                if (!wait_for_response()) {
                    state_ = ClientState::HandleError;
                    break;
                }
                state_ = ClientState::ReadResponse;
                break;
            }
            case ClientState::ReadResponse: {
                Message msg;
                if (recv_message(sock_fd_, msg) != 0) {
                    state_ = ClientState::HandleError;
                    break;
                }
                if (!is_expected_response(last_req_type_, msg.type)) {
                    state_ = ClientState::HandleError;
                    break;
                }
                retry_count_ = 0;
                if (callback_) callback_(msg);
                state_ = ClientState::CreateRequest;
                break;
            }
            case ClientState::HandleError: {
                close_socket();
                retry_count_++;
                if (retry_count_ > max_reconnections_) {
                    state_ = ClientState::Stopped;
                    break;
                }
                std::this_thread::sleep_for(std::chrono::seconds(1));
                state_ = ClientState::CreateRequest;
                break;
            }
            case ClientState::Stopped:
                break;
        }
    }
    close_socket();
}