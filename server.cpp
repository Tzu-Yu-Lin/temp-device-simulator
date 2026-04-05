#include <iostream>
#include <sstream>
#include <string>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        std::cerr << "socket failed\n";
        return 1;
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(9000);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_fd, (sockaddr*)&addr, sizeof(addr)) < 0) {
        std::cerr << "bind failed\n";
        close(server_fd);
        return 1;
    }

    if (listen(server_fd, 5) < 0) {
        std::cerr << "listen failed\n";
        close(server_fd);
        return 1;
    }

    std::cout << "Server listening on port 9000...\n";

    sockaddr_in client_addr{};
    socklen_t client_len = sizeof(client_addr);
    int client_fd = accept(server_fd, (sockaddr*)&client_addr, &client_len);
    if (client_fd < 0) {
        std::cerr << "accept failed\n";
        close(server_fd);
        return 1;
    }

    char buffer[1024];

    while (true) {
        ssize_t n = recv(client_fd, buffer, sizeof(buffer) - 1, 0);
        if (n <= 0) {
            std::cout << "Client disconnected\n";
            break;
        }

        buffer[n] = '\0';

        std::istringstream iss(buffer);
        std::string type, device_id;
        int temp, uptime;

        if (iss >> type >> device_id >> temp >> uptime) {
            std::cout << "Device: " << device_id
                      << " | Temp: " << temp
                      << " | Uptime: " << uptime << "s\n";
        } else {
            std::cout << "Invalid message: " << buffer;
        }
    }

    close(client_fd);
    close(server_fd);
    return 0;
}