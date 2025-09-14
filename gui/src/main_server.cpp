#include "../include/ProfilerServer.h"
#include <iostream>

int main() {
    // Puerto donde escuchará el servidor
    int port = 8080;

    // Crear el servidor
    ProfilerServer server;

    // Iniciar el servidor (bloqueante)
    std::cout << "Iniciando servidor de Profiler en puerto " << port << "...\n";
    server.start(port);

    return 0;
}
