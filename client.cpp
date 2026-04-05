#include <iostream>
#include <string>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main() {
    int sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd < 0) {
        std::cerr << "socket failed\n";
        return 1;
    }

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(9000);

    if (inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr) <= 0) {
        std::cerr << "invalid address\n";
        close(sock_fd);
        return 1;
    }

    if (connect(sock_fd, (sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        std::cerr << "connect failed\n";
        close(sock_fd);
        return 1;
    }

    int uptime = 0;
    int temp = 35;

    while (true) {
        std::string msg = "TEMP device01 " + std::to_string(temp) + " " + std::to_string(uptime) + "\n";

        if (send(sock_fd, msg.c_str(), msg.size(), 0) < 0) {
            std::cerr << "send failed\n";
            break;
        }

        std::cout << "Sent: " << msg;
        uptime += 2;
        temp = (temp == 35) ? 36 : 35;  // 模擬溫度變動
        sleep(2);
    }

    close(sock_fd);
    return 0;
}