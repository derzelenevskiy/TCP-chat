#include <iostream>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <cerrno>
#include <cstring>
#include <csignal>

int main() {
    std::signal(SIGPIPE, SIG_IGN);
    const int server = socket(AF_INET, SOCK_STREAM, 0);
    // AF_INET - IPv4, SOCK_STREAM - TCP

    if (server == -1) {
        std::cerr << "Failed to create a socket" << " " << std::strerror(errno) << std::endl;
        return 1;
    }
    std::cout << "Socket was created successfully" << std::endl;
    std::cout << server << std::endl;

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(5000);
    inet_pton(AF_INET, "127.0.0.1", &address.sin_addr);

    int opt = 0;

    if (setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1) {
        std::cerr << "Failed to set SO_REUSEADDR" << " " << std::strerror(errno) << std::endl;
        close(server);
        return 1;
    }

    if (bind(server, reinterpret_cast<sockaddr *>(&address), sizeof(address)) == -1) {
        std::cerr << "Failed to bind the socket" << " " << std::strerror(errno) << std::endl;
        close(server);
        return 1;
    }

    std::cout << "Binded successfully!" << std::endl;

    if (listen(server, 7) == -1) {
        std::cerr << "Failed to listen on the socket" << " " << std::strerror(errno) << std::endl;
        close(server);
        return 1;
    }

    std::cout << "Waiting for a client..." << std::endl;

    const int client = accept(server, nullptr, nullptr);

    if (client == -1) {
        std::cerr << "Failed to accept the client" << " " << std::strerror(errno) << std::endl;
        close(server);
        return 1;
    }

    std::cout << "Client connected" << std::endl;

    close(client);
    close(server);
    return 0;
}