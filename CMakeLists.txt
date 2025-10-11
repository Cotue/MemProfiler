cmake_minimum_required(VERSION 4.0)
project(Proyecto1__Datos_II)

set(CMAKE_CXX_STANDARD 20)


include_directories(include)

add_executable(MemoryProfilerTest
    src/main.cpp
    src/MemProfiler.cpp
    src/ProfilerReporter.cpp
    library.cpp
        include/MemoryOverride.h
)

# C++
set(CMAKE_PREFIX_PATH "C:/Qt/6.9.2/mingw_64")
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Buscar Qt6
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Network Charts)

# -----------------------------
# LIBRERÍA MemProfilerLib
# -----------------------------
add_library(MemProfilerLib STATIC
        src/MemProfiler.cpp
        src/ProfilerReporter.cpp
        src/main.cpp
)

target_include_directories(MemProfilerLib PUBLIC
        lib/include
)

# Linkear Winsock (para ProfilerReporter)
target_link_libraries(MemProfilerLib PRIVATE ws2_32)

# -----------------------------
# Ejecutable de prueba (main.cpp)
# -----------------------------
add_executable(memprofiler_test
        gui/src/main.cpp
)

target_include_directories(memprofiler_test PRIVATE
        lib/include
)

target_link_libraries(memprofiler_test PRIVATE MemProfilerLib)

# -----------------------------
# GUI
# -----------------------------
add_executable(memprofiler_gui
        gui/src/main.cpp
        gui/src/ProfilerServer.cpp
)

target_include_directories(memprofiler_gui PRIVATE
        gui/include
        lib/include
)


target_link_libraries(memprofiler_gui PRIVATE
        MemProfilerLib
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        Qt6::Network
        Qt6::Charts
)

qt_standard_project_setup() # habilita MOC, UIC, RCC

add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
include_directories(${CMAKE_SOURCE_DIR}/include)
#add_compile_options(-include "${CMAKE_SOURCE_DIR}/include/MemoryOverride.h")

# -----------------------------
# Server
# -----------------------------
add_executable(memprofiler_server
        gui/src/main_server.cpp
        gui/src/ProfilerServer.cpp
)

target_include_directories(memprofiler_server PRIVATE
        gui/include
        lib/include
)

target_link_libraries(memprofiler_server PRIVATE
        MemProfilerLib
        Qt6::Network
        ws2_32
)

# Enlace con ws2_32, ya que no estamos en VSCode
target_link_libraries(MemoryProfilerTest ws2_32)



