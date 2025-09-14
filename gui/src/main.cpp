#include <iostream>
#include "../../lib/include/MemProfiler.h"
#include "../../lib/include/ProfilerReporter.h"

int main() {
    MemProfiler& profiler = MemProfiler::getInstance();

    // Asignaciones simuladas
    int* a = new int(10);
    int* b = new int[5];

    profiler.registerAlloc(a, sizeof(int), "int", __FILE__, __LINE__);
    profiler.registerAlloc(b, sizeof(int) * 5, "int[5]", __FILE__, __LINE__);

    // Liberar solo uno para simular leak
    delete a;
    profiler.registerFree(a);

    // b se queda sin liberar (leak)

    // Generar JSON
    std::string json = profiler.getAllocationsJson();
    std::cout << "JSON generado:\n" << json << std::endl;

    // Guardar en archivo opcional
    ProfilerReporter reporter;
    reporter.saveToFile("allocations.json", json);

    return 0;
}
