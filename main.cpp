#include <iostream>
#include "../include/MemProfiler.h"
#include "../library.h"

#include "MemoryOverride.h"

using namespace std;

int main() {
    std::cout << "Inicio del programa de prueba de memoria\n";



    // Asignaciones de prueba
    int* x = new int(42);
    int* y = new int[5];

    delete x;

    std::cout << "\nFin del programa, ahora mostramos leaks:\n";
    MemProfiler::getInstance().reportLeaks();
    return 0;
}