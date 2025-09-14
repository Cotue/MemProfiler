#ifndef MEMORYMAP_H
#define MEMORYMAP_H

#include <string>
#include <chrono>
#pragma once
struct MemoryMap {
    void* address;   // Dirección de memoria asignada
    size_t size;     // Tamaño en bytes
    std::string type; // Tipo de dato (opcional, según el registro)
    std::string file; // Archivo fuente
    int line;         // Línea de código
    std::chrono::time_point<std::chrono::high_resolution_clock> timestamp;
};

#endif // MEMORYMAP_H