#include "../include/history.h"
#include "../include/server_session.h"

#include <arpa/inet.h>
#include <atomic>
#include <cerrno>
#include <csignal>
#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <thread>
#include <unistd.h>


void handle_client(int client_fd, HistoryManager* history, std::atomic<bool>* running) {
    ServerSession session(client_fd, *history, *running);
    session.run();
}

int main() {
    std::signal(SIGPIPE, SIG_IGN);

    const int server = socket(AF_INET, SOCK_STREAM, 0);
    if (server == -1) {
        std::cerr << "Failed to create a socket " << std::strerror(errno) << std::endl;
        return 1;
    }

    int opt = 1;
    if (setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1) {
        std::cerr << "Failed to set SO_REUSEADDR " << std::strerror(errno) << std::endl;
        close(server);
        return 1;
    }

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(5000);
    inet_pton(AF_INET, "127.0.0.1", &address.sin_addr);

    if (bind(server, reinterpret_cast<sockaddr*>(&address), sizeof(address)) == -1) {
        std::cerr << "Failed to bind the socket " << std::strerror(errno) << std::endl;
        close(server);
        return 1;
    }

    if (listen(server, 7) == -1) {
        std::cerr << "Failed to listen on the socket " << std::strerror(errno) << std::endl;
        close(server);
        return 1;
    }

    std::cout << "Waiting for clients..." << std::endl;

    HistoryManager history("chat_history.txt");
    std::atomic<bool> running(true);


    while (true) {
        const int client = accept(server, nullptr, nullptr);
        if (client == -1) {
            std::cerr << "Failed to accept the client " << std::strerror(errno) << std::endl;
            continue;
        }

        std::cout << "Client connected" << std::endl;

        std::thread t(handle_client, client, &history, &running);
        t.detach();
    }

    close(server);
    return 0;
}