#include "MemProfiler.h"
#include <iostream>
#include <sstream>
#include <chrono>
#include <unordered_map>

#include "MemProfiler.h"
#include <iostream>
#include <sstream>
#include <chrono>


MemProfiler& MemProfiler::getInstance() {
    static MemProfiler instance;
    return instance;
}

MemProfiler::MemProfiler() {
    std::cout << "[MemProfiler] Constructor called\n";
}

MemProfiler::~MemProfiler() {
    std::cout << "[MemProfiler] Destructor called\n";
}

void MemProfiler::registerAlloc(void* ptr, std::size_t size, const std::string& type,
                                const std::string& file, int line) {
    std::uintptr_t key = reinterpret_cast<std::uintptr_t>(ptr);
    allocations[key] = MemoryMap{ptr, size, type, file, line};
    std::cout << "[MemProfiler] registerAlloc: " << ptr << " size=" << size << "\n";
}

void MemProfiler::registerFree(void* ptr) {
    std::uintptr_t key = reinterpret_cast<std::uintptr_t>(ptr);
    size_t erased = allocations.erase(key);
    std::cout << "[MemProfiler] registerFree: " << ptr << " erased=" << erased << "\n";
}

std::string MemProfiler::getAllocationsJson() const {
    std::ostringstream oss;
    oss << "[";
    bool first = true;
    for (const auto& [key, mem] : allocations) {
        if (!first) oss << ",";
        oss << "{"
            << "\"address\":\"" << mem.address << "\","
            << "\"size\":" << mem.size << ","
            << "\"type\":\"" << mem.type << "\","
            << "\"file\":\"" << mem.file << "\","
            << "\"line\":" << mem.line
            << "}";
        first = false;
    }
    oss << "]";
    return oss.str();
}

void MemProfiler::reportLeaks() const {
    std::cout << "[MemProfiler] reportLeaks called\n";
    for (const auto& [key, mem] : allocations) {
        std::cout << "Leak detected: " << mem.address
                  << " Size: " << mem.size
                  << " Type: " << mem.type
                  << " File: " << mem.file
                  << " Line: " << mem.line
                  << "\n";
    }
}






