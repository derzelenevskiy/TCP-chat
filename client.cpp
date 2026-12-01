#include <iostream>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int client = socket(AF_INET, SOCK_STREAM, 0);
    if (client == -1) {
        std::cerr << "Failed to create a socket" << std::endl;
        return 1;
    }

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(5000);
    inet_pton(AF_INET, "127.0.0.1", &address.sin_addr);

    if (connect(client, (sockaddr*)&address, sizeof(address)) == -1) {
        std::cerr << "Failed to connect to the server" << std::endl;
        close(client);
        return 1;
    }

    std::cout << "Connected to server!" << std::endl;

    close(client);
    return 0;
}