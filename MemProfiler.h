#ifndef MEMPROFILER_H
#define MEMPROFILER_H
#include <cstdint>
#include "MemoryMap.h"
#include <unordered_map>
#include <string>

class MemProfiler {
public:
    static MemProfiler& getInstance();

    void registerAlloc(void* ptr, std::size_t size, const std::string& type,
                       const std::string& file, int line);

    void registerFree(void* ptr);
    std::string getAllocationsJson() const;
    void reportLeaks() const;

private:
    MemProfiler();
    ~MemProfiler();

    std::unordered_map<std::uintptr_t, MemoryMap> allocations;
};

#endif






