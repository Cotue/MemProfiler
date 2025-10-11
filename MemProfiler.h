#ifndef MEMPROFILER_H
#define MEMPROFILER_H
#pragma once
#include <cstddef>
#include <memory>
#include <string>
#include "MemoryMap.h"
// Forward declaration de MemoryMap (oculto al usuario)
struct MemoryMap;

class MemProfiler {
public:
    static MemProfiler& getInstance();

    void registerAlloc(void* ptr, size_t size, const std::string& type,
                   const std::string& file, int line);


    void registerFree(void* ptr);

    void reportLeaks() const;
    std::string getAllocationsJson() const;


private:
    // Puntero a la implementación (oculta en .cpp)
    struct Impl;
    std::unique_ptr<Impl> pImpl;
    MemProfiler();
    ~MemProfiler();

    MemProfiler(const MemProfiler&) = delete;
    MemProfiler& operator=(const MemProfiler&) = delete;

};

#endif // MEMPROFILER_H
