#include <iostream>
#include <winsock2.h>
#include <process.h>

#include "RLECompression.h"
#include "FileHandler.h"

#pragma comment(lib, "ws2_32.lib")

unsigned __stdcall handleClient(void* arg) {
    SOCKET clientSocket = *(SOCKET*)arg;
    delete (SOCKET*)arg;

    std::string request;
    char buffer[4096];

    // SAFE receive loop (handles TCP fragmentation)
    while (true) {
        int bytes = recv(clientSocket, buffer, sizeof(buffer), 0);
        if (bytes <= 0) break;
        request.append(buffer, bytes);
    }

    // Defensive protocol validation
    size_t p1 = request.find('|');
    size_t p2 = request.find('|', p1 + 1);

    if (p1 == std::string::npos || p2 == std::string::npos) {
        std::string err = "PROTOCOL ERROR";
        send(clientSocket, err.c_str(), err.size(), 0);
        closesocket(clientSocket);
        return 0;
    }

    std::string command  = request.substr(0, p1);
    std::string filename = request.substr(p1 + 1, p2 - p1 - 1);
    std::string data     = request.substr(p2 + 1);

    CompressionAlgorithm* algo = new RLECompression();
    std::string result;

    if (command == "COMPRESS") {
        result = algo->compress(data);
        FileHandler::writeFile("compressed_" + filename, result);
    }
    else if (command == "DECOMPRESS") {
        result = algo->decompress(data);
        FileHandler::writeFile("decompressed_" + filename, result);
    }
    else {
        result = "INVALID COMMAND";
    }

    delete algo;

    send(clientSocket, result.c_str(), result.size(), 0);
    closesocket(clientSocket);
    return 0;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(serverSocket, 5);

    std::cout << "Server running on port 8080...\n";

    while (true) {
        SOCKET clientSocket = accept(serverSocket, nullptr, nullptr);
        SOCKET* pClient = new SOCKET(clientSocket);
        _beginthreadex(nullptr, 0, handleClient, pClient, 0, nullptr);
    }

    closesocket(serverSocket);
    WSACleanup();
    return 0;
}
