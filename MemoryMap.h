#ifndef MEMORYMAP_H
#define MEMORYMAP_H

#include <string>
#include <cstddef>

struct MemoryMap {
    void* address;
    std::size_t size;
    std::string type;
    std::string file;
    int line;
};

#endif




