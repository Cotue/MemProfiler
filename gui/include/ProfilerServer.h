#ifndef PROFILERSERVER_H
#define PROFILERSERVER_H

#include <string>

class ProfilerServer {
public:
    // Inicia el servidor en el puerto especificado
    void start(int port);

private:
    // Maneja la conexión de un cliente y recibe su JSON
    void handleClient(int clientSocket);
};

#endif // PROFILERSERVER_H


