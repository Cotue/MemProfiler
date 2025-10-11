#ifndef PROYECTO1__DATOS_II_LIBRARY_H
#define PROYECTO1__DATOS_II_LIBRARY_H
#include <iostream>


// Sobrecarga con file/line para macro de archivo y línea
void* operator new(std::size_t size, const char* file, int line);
void* operator new[](std::size_t size, const char* file, int line);

// sized deallocation (C++14+)
void operator delete(void* ptr, std::size_t) noexcept;
void operator delete[](void* ptr, std::size_t) noexcept;
#endif // PROYECTO1__DATOS_II_LIBRARY_H
