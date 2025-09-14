#ifndef PROFILERREPORTER_H
#define PROFILERREPORTER_H

#include <string>
#include <vector>
#include "MemoryMap.h"

class ProfilerReporter {
public:
    ProfilerReporter() = default;

    void saveToFile(const std::string& filename, const std::string& json) const;
    void sendToServer(const std::string& host, int port, const std::string& json) const;
};


#endif // PROFILERREPORTER_H
