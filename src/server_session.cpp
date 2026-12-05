#include "../include/server_session.h"

#include <iostream>
#include <unistd.h>
#include <poll.h>
#include <cerrno>


ServerSession::ServerSession(int socket, HistoryManager &historyManager, std::atomic<bool>& running):
    socketFd(socket),
    historyManager(historyManager),
    runningFlag(running),
    inboundMsg(),
    outboundMsg() {}

ServerSession::~ServerSession() {
    if (this->socketFd != -1) {
        close(this->socketFd);
    }
    this->socketFd = -1;
}


bool ServerSession::waitForRequest() {
    pollfd pfd{};
    pfd.fd = this->socketFd;
    pfd.events = POLLIN;

    while (this->runningFlag) {
        pfd.revents = 0;
        int res = poll(&pfd, 1, 500);

        if (res == -1) {
            if (errno == EINTR) continue;
            return false;
        }
        if (res == 0) continue;

        if (pfd.revents & (POLLERR | POLLNVAL)) return false;
        if (pfd.revents & (POLLIN | POLLHUP)) return true;
    }
    return false;
}

void ServerSession::run() {
    while (this->state != ServerState::Stopped) {
        switch (this->state) {
            case ServerState::WaitingForRequest: {
                if (!this->runningFlag) {
                    this->state = ServerState::Stopped;
                    break;
                }
                if (!waitForRequest()) {
                    this->state = ServerState::Error;
                    break;
                }
                if (recv_message(this->socketFd, this->inboundMsg) != 0) {
                    this->state = ServerState::Error;
                    break;
                }
                this->state = ServerState::ProcessingRequest;
                break;
            }

            case ServerState::ProcessingRequest: {
                switch (this->inboundMsg.type) {
                    case MessageType::Ping: {
                        this->outboundMsg.type = MessageType::Pong;
                        this->outboundMsg.data = "";
                        break;
                    }
                    case MessageType::Message: {
                        if (!this->historyManager.addMessage(this->inboundMsg.data)) {
                            this->outboundMsg.type = MessageType::Error;
                            this->outboundMsg.data = "Request processing error";
                        }
                        else {
                            this->outboundMsg.type = MessageType::Success;
                            this->outboundMsg.data = "OK";
                        }
                        break;
                    }
                    case MessageType::GetHistory: {
                        this->outboundMsg.type = MessageType::HistoryResponse;
                        this->outboundMsg.data = this->historyManager.getHistory();
                        break;
                    }
                    case MessageType::ClearHistory: {
                        this->outboundMsg.type = MessageType::ClearHistoryResponse;
                        this->historyManager.clearHistory();
                        break;
                    }
                    default: {
                        this->outboundMsg.type = MessageType::Error;
                        this->outboundMsg.data = "Invalid request type";
                        break;
                    }
                }
                this->state = ServerState::SendingResponse;
                break;
            }

            case ServerState::SendingResponse: {
                if (send_message(this->socketFd, this->outboundMsg) != 0) {
                    this->state = ServerState::Error;
                    break;
                }
                this->state = ServerState::WaitingForRequest;
                break;
            }

            case ServerState::Error: {
                if (this->socketFd != -1) {
                    close(this->socketFd);
                }
                this->socketFd = -1;
                this->state = ServerState::Stopped;
                break;
            }

            case ServerState::Stopped: break;
        }
    }
}
