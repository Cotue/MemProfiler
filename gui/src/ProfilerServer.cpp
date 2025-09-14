#include "ProfilerServer.h"
#include <iostream>
#include <winsock2.h>
#pragma comment(lib, "ws2_32.lib")
#include "ProfilerServer.h"
#include <iostream>

void ProfilerServer::start(int port) {
    WSADATA wsaData;
    SOCKET serverSocket, clientSocket;
    sockaddr_in server, client;
    int c = sizeof(sockaddr_in);

    if (WSAStartup(MAKEWORD(2,2), &wsaData) != 0) {
        std::cerr << "Error al iniciar Winsock\n";
        return;
    }

    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == INVALID_SOCKET) {
        std::cerr << "No se pudo crear el socket\n";
        WSACleanup();
        return;
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(port);

    if (bind(serverSocket, (struct sockaddr*)&server, sizeof(server)) == SOCKET_ERROR) {
        std::cerr << "Error en bind\n";
        closesocket(serverSocket);
        WSACleanup();
        return;
    }

    listen(serverSocket, 3);
    std::cout << "Servidor esperando conexiones en puerto " << port << "...\n";

    clientSocket = accept(serverSocket, (struct sockaddr*)&client, &c);
    if (clientSocket == INVALID_SOCKET) {
        std::cerr << "Error en accept\n";
        closesocket(serverSocket);
        WSACleanup();
        return;
    }

    handleClient(clientSocket);

    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();
}

void ProfilerServer::handleClient(int clientSocket) {
    char buffer[4096];
    int bytesRead = recv(clientSocket, buffer, sizeof(buffer)-1, 0);

    if (bytesRead > 0) {
        buffer[bytesRead] = '\0';
        std::string receivedJson(buffer);
        std::cout << "JSON recibido:\n" << receivedJson << std::endl;
    } else {
        std::cerr << "Error al recibir datos del cliente\n";
    }
}
