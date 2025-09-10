cmake_minimum_required(VERSION 3.20)
project(MemProfiler LANGUAGES CXX)

# Estándar C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Indicar donde está Qt6 (solo si CMake no lo detecta automáticamente)
# En CLion: -DQt6_DIR="C:/Qt/6.9.2/mingw_64/lib/cmake/Qt6"

# Agregar subdirectorios
add_subdirectory(lib)
add_subdirectory(gui)
