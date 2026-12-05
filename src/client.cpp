#include "../include/blockingQueue.h"
#include "../include/client_session.h"
#include "../include/protocol.h"

#include <csignal>
#include <iostream>
#include <string>
#include <thread>


void on_response(const Message& resp) {
    if (resp.type == MessageType::Pong) {
        std::cout << "[Server] pong\n";
    }
    else if (resp.type == MessageType::Success) {
        std::cout << "[Server] OK\n";
    }

    else if (resp.type == MessageType::HistoryResponse) {
        std::cout << "=== История чата ===\n";

        if (resp.data.empty()) {
            std::cout << "(пусто)\n";
        }

        else {
            std::cout << resp.data;
        }
        std::cout << "====================\n";
    }

    else if (resp.type == MessageType::Error) {
        std::cout << "[Ошибка] " << resp.data << "\n";
    }
}

void run_session(ClientSession* session, blockingQueue<Message>* request_queue) {
    session->run();
    request_queue->stop();
}

int main() {
    std::signal(SIGPIPE, SIG_IGN);

    blockingQueue<Message> request_queue;
    ClientSession session("127.0.0.1", 5000, request_queue, on_response);


    std::thread session_thread(run_session, &session, &request_queue);

    std::cout << "Команды: /ping, /history, /clear, /exit или любой текст для чата\n";

    std::string line;
    while (std::getline(std::cin, line)) {
        if (line == "/exit") {
            break;
        }
        if (line.empty()) {
            continue;
        }

        Message req{};
        if (line == "ping" || line == "/ping") {
            req.type = MessageType::Ping;
        }
        else if (line == "/history") {
            req.type = MessageType::GetHistory;
        }
        else if (line == "/clear") {
            req.type = MessageType::ClearHistory;
        }
        else {
            req.type = MessageType::Message;
            req.data = line;
        }

        if (!request_queue.push(req)) {
            std::cout << "Нет связи с сервером\n";
            break;
        }
    }

    request_queue.stop();
    session_thread.join();

    return 0;
}