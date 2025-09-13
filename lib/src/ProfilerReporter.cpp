#include "ProfilerReporter.h"
#include <fstream>
#include <sstream>

std::string ProfilerReporter::generateJson(
        const std::vector<MemoryMap>& allocations) const {
    std::ostringstream oss;
    oss << "{\n  \"allocations\": [\n";

    for (size_t i = 0; i < allocations.size(); ++i) {
        const auto& entry = allocations[i];
        oss << "    {\n"
            << "      \"address\": \"" << entry.address << "\",\n"
            << "      \"size\": " << entry.size << ",\n"
            << "      \"file\": \"" << entry.file << "\",\n"
            << "      \"line\": " << entry.line << "\n"
            << "    }";

        if (i + 1 < allocations.size())
            oss << ",";
        oss << "\n";
    }

    oss << "  ]\n}";
    return oss.str();
}

void ProfilerReporter::saveToFile(
        const std::string& filename,
        const std::vector<MemoryMap>& allocations) const {
    std::ofstream out(filename);
    if (!out) return;
    out << generateJson(allocations);
}

