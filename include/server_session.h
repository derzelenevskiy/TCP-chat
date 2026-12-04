#pragma once
#include <atomic>

#include "history.h"
#include "protocol.h"

enum class ServerState {
    WaitingForRequest,
    ProcessingRequest,
    SendingResponse,
    Error,
    Stopped
};

class ServerSession {
    int socketFd = -1;
    HistoryManager& historyManager;
    std::atomic<bool>& runningFlag;

    ServerState state = ServerState::WaitingForRequest;
    Message inboundMsg;
    Message outboundMsg;

    bool waitForRequest();
public:
    ServerSession(int socket, HistoryManager& historyManager, std::atomic<bool>& running);
    ~ServerSession();

    void run();
};