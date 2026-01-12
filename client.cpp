#include <iostream>
#include <winsock2.h>
#include <algorithm>

#include "FileHandler.h"

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (sockaddr*)&serverAddr, sizeof(serverAddr));

    std::string choice;
    std::cout << "Enter COMPRESS or DECOMPRESS: ";
    std::cin >> choice;
    std::transform(choice.begin(), choice.end(), choice.begin(), ::toupper);

    std::string filename;
    std::cout << "Enter filename: ";
    std::cin >> filename;

    std::string data = FileHandler::readFile(filename);

    if (data.empty()) {
        std::cout << "File not found or empty.\n";
        return 0;
    }

    std::string message = choice + "|" + filename + "|" + data;

    send(sock, message.c_str(), message.size(), 0);
    shutdown(sock, SD_SEND);   // IMPORTANT

    char buffer[4096] = {0};
    recv(sock, buffer, sizeof(buffer), 0);

    std::cout << "Server processed file successfully.\n";

    closesocket(sock);
    WSACleanup();
    return 0;
}
