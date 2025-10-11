#include "../include/MemProfiler.h"

#include <iostream>
#include "../include/MemoryMap.h"
#include <memory>   // necesario para std::unique_ptr y std::make_unique

#include <unordered_map>
#include <mutex>
#include <sstream>
#include <string>

// ===== PIMPL Implementation =====
struct MemProfiler::Impl {
    std::unordered_map<uintptr_t, MemoryMap> allocations;
    mutable std::mutex mtx;
};

// ===== Constructor / Destructor =====
MemProfiler::MemProfiler() : pImpl(std::make_unique<Impl>()) {}
MemProfiler::~MemProfiler() = default;

// ===== Singleton =====
MemProfiler& MemProfiler::getInstance() {
    static MemProfiler instance;
    return instance;
}

// ===== Registro de memoria =====
void MemProfiler::registerAlloc(void* ptr, size_t size, const std::string& type,
                                const std::string& file, int line) {
    auto now = std::chrono::high_resolution_clock::now();
    std::lock_guard<std::mutex> lock(pImpl->mtx);
    uintptr_t key = reinterpret_cast<uintptr_t>(ptr);
    pImpl->allocations[key] = MemoryMap{ ptr, size, type, file, line, now };
}


void MemProfiler::registerFree(void* ptr) {
    uintptr_t key = reinterpret_cast<uintptr_t>(ptr);
    size_t erased = pImpl->allocations.erase(key);
}

// ===== Obtener JSON de asignaciones =====
std::string MemProfiler::getAllocationsJson() const {
    std::lock_guard<std::mutex> lock(pImpl->mtx);
    std::ostringstream oss;
    oss << "[";
    bool first = true;

    for (const auto& [ptr, reg] : pImpl->allocations) {
        if (!first) oss << ",";
        oss << "{"
        << "\"address\":\"" << reinterpret_cast<uintptr_t>(ptr) << "\","
        << "\"size\":" << reg.size << ","
        << "\"type\":\"" << reg.type << "\","
        << "\"file\":\"" << reg.file << "\","
        << "\"line\":" << reg.line
        << "}";

        first = false;
    }

    oss << "]";
    return oss.str();
}

// ===== Reporte de leaks (opcional) =====
void MemProfiler::reportLeaks() const {
    std::lock_guard<std::mutex> lock(pImpl->mtx);
    for (const auto& [ptr, reg] : pImpl->allocations) {
        std::cout << "Leak detected: " << ptr
                  << " Size: " << reg.size
                  << " Type: " << reg.type
                  << " File: " << reg.file
                  << " Line: " << reg.line
                  << std::endl;
    }
}


