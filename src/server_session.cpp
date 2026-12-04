#include "../include/server_session.h"

#include <iostream>
#include <unistd.h>
#include <sys/poll.h>


ServerSession::ServerSession(int socket, HistoryManager &historyManager, std::atomic<bool>& running):
    socketFd(socket),
    historyManager(historyManager),
    runningFlag(running),
    inboundMsg(),
    outboundMsg() {}

bool ServerSession::waitForRequest() {
    pollfd pfd{};
    pfd.fd = this->socketFd;
    pfd.events = POLLIN;

    int res;
    do res = poll(&pfd, 1, 500);
    while (res == 0 && errno == EINTR);

    if (res <= 0 || (pfd.revents & (POLLERR | POLLNVAL))) return false;

    return (pfd.revents & (POLLIN | POLLHUP)) != 0;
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
                if (!recv_message(this->socketFd, this->inboundMsg)) {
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
                if (!send_message(this->socketFd, this->outboundMsg)) {
                    this->state = ServerState::Error;
                    break;
                }
                this->state = ServerState::WaitingForRequest;
                break;
            }

            case ServerState::Error: {
                close(this->socketFd);
                this->state = ServerState::Stopped;
            }

            case ServerState::Stopped: break;
        }
    }
}
