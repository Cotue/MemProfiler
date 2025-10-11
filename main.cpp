#include "../include/MemProfiler.h"
#include "../include/ProfilerReporter.h"

#include <vector>
#include <iostream>
#include <thread>
#include <chrono>
#include <cstdlib>

int main() {
    std::cout << "[Test] Iniciando Memory Profiler Test..." << std::endl;

    // ----------------------
    // Crear ProfilerReporter
    // ----------------------
    ProfilerReporter reporter;
    std::cout << "[Test] ProfilerReporter creado" << std::endl;

    // ----------------------
    // Obtener instancia del profiler
    // ----------------------
    std::cout << "[Test] Antes de getInstance()" << std::endl;
    MemProfiler& profiler = MemProfiler::getInstance();
    std::cout << "[Test] Profiler obtenido" << std::endl;

    // ----------------------
    // Vector para almacenar punteros
    // ----------------------
    std::vector<void*> allocations;

    int t = 0;
    while (t < 20) { // Limitar a 20 iteraciones para pruebas
        std::cout << "\n[Test] Iteración " << t << std::endl;

        // Simular asignaciones aleatorias
        int size = rand() % 200 + 50;
        char* block = new char[size];
        std::cout << "[Test] Asignando memoria de tamaño " << size << " en " << static_cast<void*>(block) << std::endl;

        profiler.registerAlloc(block, size, "char[]", __FILE__, __LINE__);
        allocations.push_back(block);

        // Liberar algunas para simular memoria usada
        if (allocations.size() > 5) {
            void* ptr = allocations.front();
            delete[] static_cast<char*>(ptr);
            profiler.registerFree(ptr);
            allocations.erase(allocations.begin());
            std::cout << "[Test] Memoria liberada: " << ptr << std::endl;
        }

        // Generar JSON actual
        std::string json = profiler.getAllocationsJson();
        std::cout << "[Test] JSON generado: " << json << std::endl;

        // Intentar enviar al servidor
        std::cout << "[Test] Intentando enviar JSON al servidor..." << std::endl;
        reporter.sendToServer("127.0.0.1", 8080, json);
        std::cout << "[Test] JSON enviado al servidor" << std::endl;

        t++;
        std::this_thread::sleep_for(std::chrono::milliseconds(500)); // cada 0.5s
    }

    // Liberar memoria restante
    for (void* ptr : allocations) {
        delete[] static_cast<char*>(ptr);
        profiler.registerFree(ptr);
    }

    // Reportar leaks finales
    profiler.reportLeaks();

    std::cout << "[Test] Memory Profiler Test finalizado" << std::endl;

    return 0;
}






