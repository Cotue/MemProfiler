#include "library.h"
#include "include\MemProfiler.h"
#include "include\MemoryMap.h"
#include <iostream>


using namespace std;

// Variable de bandera entrada para evitar reasignaciones dentro del MemProfiler
static thread_local bool g_inNewDelete = false;


// Para sobrecargar el operador new y crear el memorymap que se guardará en el arreglo/ dirección de memoria.
void* operator new(size_t size) {
    if (g_inNewDelete) {
        return malloc(size);
    }
    g_inNewDelete = true;

    void* ptr = malloc(size);
    if (!ptr) throw std::bad_alloc{};

    MemProfiler::getInstance().registerAlloc(ptr, size, "object", __FILE__, __LINE__);
    g_inNewDelete = false;
    return ptr;
}


// Al igual que con  new[], delete y delete[]
void* operator new[](size_t size) {
    if (g_inNewDelete) {
        return malloc(size);
    }
    // Para evitar que se vuelva a llamar a new dentro de la clase y luego se utilice malloc directamente
    g_inNewDelete = true;

    void *ptr = malloc(size);
    if (!ptr) throw std::bad_alloc{};

    MemProfiler::getInstance().registerAlloc(ptr, size, "object", __FILE__, __LINE__);

    g_inNewDelete = false;
    return ptr;
}

// -------- operator new (con file/line) --------
void* operator new(std::size_t size, const char* file, int line) {
    if (g_inNewDelete) {
        return std::malloc(size);
    }
    g_inNewDelete = true;
    void* ptr = std::malloc(size);
    if (!ptr) throw std::bad_alloc{};
    MemProfiler::getInstance().registerAlloc(ptr, size, "object", file, line);
    g_inNewDelete = false;
    return ptr;
}

void* operator new[](std::size_t size, const char* file, int line) {
    if (g_inNewDelete) {
        return std::malloc(size);
    }
    g_inNewDelete = true;
    void* ptr = std::malloc(size);
    if (!ptr) throw std::bad_alloc{};
    MemProfiler::getInstance().registerAlloc(ptr, size, "array", file, line);
    g_inNewDelete = false;
    return ptr;
}


void operator delete(void* ptr) noexcept  {
    if (!ptr) return;

    if (g_inNewDelete) {
        free(ptr);
        return;
    }
    g_inNewDelete = true;

    MemProfiler::getInstance().registerFree(ptr);
    g_inNewDelete = false;
    free(ptr);
}


void operator delete[](void* ptr) noexcept {
    if (!ptr) return;
    if (g_inNewDelete) {
        free(ptr);
        return;
    }

    g_inNewDelete = true;
    MemProfiler::getInstance().registerFree(ptr);
    g_inNewDelete = false;
    free(ptr);
}

// -------- sized deallocation (delegan a las no-sized) --------
void operator delete(void* ptr, std::size_t) noexcept {
    operator delete(ptr);
}

void operator delete[](void* ptr, std::size_t) noexcept {
    operator delete[](ptr);
}