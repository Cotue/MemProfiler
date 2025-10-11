#include "../include/ProfilerReporter.h"
#include <fstream>
#include <sstream>
#include <winsock2.h>
#include <iostream>
#pragma comment(lib, "ws2_32.lib")
void ProfilerReporter::saveToFile(const std::string& filename, const std::string& json) const {
    std::ofstream out(filename);
    if (!out) {
        std::cerr << "Error: no se pudo abrir el archivo " << filename << std::endl;
        return;
    }
    out << json;
}

void ProfilerReporter::sendToServer(const std::string& host, int port, const std::string& json) const {
    WSADATA wsaData;
    SOCKET sock;
    sockaddr_in server;

    if (WSAStartup(MAKEWORD(2,2), &wsaData) != 0) {
        std::cerr << "Error al iniciar Winsock\n";
        return;
    }

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == INVALID_SOCKET) {
        std::cerr << "Error al crear socket\n";
        WSACleanup();
        return;
    }

    server.sin_addr.s_addr = inet_addr(host.c_str());
    server.sin_family = AF_INET;
    server.sin_port = htons(port);

    if (connect(sock, (struct sockaddr*)&server, sizeof(server)) < 0) {
        std::cerr << "Error al conectar con el servidor\n";
        closesocket(sock);
        WSACleanup();
        return;
    }

    send(sock, json.c_str(), json.size(), 0);

    closesocket(sock);
    WSACleanup();
}

