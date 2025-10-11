#include "ProfilerServer.h"
#include <winsock2.h>
#include <iostream>
#include <thread>
#include <QMetaObject>
#pragma comment(lib, "ws2_32.lib")

ProfilerServer::ProfilerServer(QObject *parent) : QObject(parent) {}

void ProfilerServer::start(int port) {
    std::thread([this, port]() {
        WSADATA wsaData;
        if (WSAStartup(MAKEWORD(2,2), &wsaData) != 0) {
            std::cerr << "Error al iniciar Winsock\n";
            return;
        }

        SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);
        if (serverSocket == INVALID_SOCKET) {
            std::cerr << "No se pudo crear el socket\n";
            WSACleanup();
            return;
        }

        sockaddr_in serverAddr;
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_addr.s_addr = INADDR_ANY;
        serverAddr.sin_port = htons(port);

        if (bind(serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
            std::cerr << "Error en bind\n";
            closesocket(serverSocket);
            WSACleanup();
            return;
        }

        if (listen(serverSocket, 5) == SOCKET_ERROR) {
            std::cerr << "Error en listen\n";
            closesocket(serverSocket);
            WSACleanup();
            return;
        }

        std::cout << "Servidor escuchando en puerto " << port << "...\n";

        while (true) {
            sockaddr_in clientAddr;
            int clientAddrLen = sizeof(clientAddr);
            SOCKET clientSocket = accept(serverSocket, (struct sockaddr*)&clientAddr, &clientAddrLen);

            if (clientSocket != INVALID_SOCKET) {
                // Manejar cada cliente en su propio hilo
                std::thread([this, clientSocket]() {
                    handleClient(clientSocket);
                    closesocket(clientSocket);
                }).detach();
            }
        }

        closesocket(serverSocket);
        WSACleanup();
    }).detach();
}

void ProfilerServer::handleClient(SOCKET clientSocket) {
    char buffer[4096];
    int bytesRead = recv(clientSocket, buffer, sizeof(buffer)-1, 0);

    if (bytesRead > 0) {
        buffer[bytesRead] = '\0';
        std::string receivedJson(buffer);
        std::cout << "JSON recibido:\n" << receivedJson << std::endl;

        // Emitir señal a la GUI de manera thread-safe
        QMetaObject::invokeMethod(this, [this, receivedJson]() {
            emit jsonDataReceived(QString::fromStdString(receivedJson));
        }, Qt::QueuedConnection);

    } else {
        std::cerr << "Error al recibir datos del cliente\n";
    }
}


