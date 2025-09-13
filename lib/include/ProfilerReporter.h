#ifndef PROFILERREPORTER_H
#define PROFILERREPORTER_H

#include <string>
#include <vector>
#include "MemoryMap.h"

class ProfilerReporter {
public:
    ProfilerReporter() = default;

    // Genera un JSON con todos los registros
    std::string generateJson(const std::vector<MemoryMap>& allocations) const;

    // Guarda el JSON en un archivo
    void saveToFile(const std::string& filename,
                    const std::vector<MemoryMap>& allocations) const;
};

#endif // PROFILERREPORTER_H
