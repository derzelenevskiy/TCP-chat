#include <iostream>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int server = socket(AF_INET, SOCK_STREAM, 0);
    // AF_INET - IPv4, SOCK_STREAM - TCP

    if (server == -1) {
        std::cerr << "Failed to create a socket" << std::endl;
        return 1;
    }
    std::cout << "Socket was created successfully" << std::endl;
    std::cout << server << std::endl;

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(5000);
    inet_pton(AF_INET, "127.0.0.1", &address.sin_addr);

    if (bind(server, (sockaddr*)&address, sizeof(address)) == -1) {
        std::cerr << "Failed to bind the socket" << std::endl;
        close(server);
        return 1;
    }

    std::cout << "Binded successfully!" << std::endl;

    if (listen(server, 7) == -1) {
        std::cerr << "Failed to listen on the socket" << std::endl;
        close(server);
        return 1;
    }

    std::cout << "Waiting for a client..." << std::endl;

    int client = accept(server, nullptr, nullptr);

    if (client == -1) {
        std::cerr << "Failed to accept the client" << std::endl;
        close(server);
        return 1;
    }

    std::cout << "Client connected" << std::endl;

    close(client);
    close(server);
    return 0;
}