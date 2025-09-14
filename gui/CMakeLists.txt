cmake_minimum_required(VERSION 3.20)
project(memprofiler_gui LANGUAGES CXX)

# Estándar C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Buscar Qt6 con los módulos necesarios
find_package(Qt6 REQUIRED COMPONENTS Core Network)

# --- Ejecutable GUI ---
add_executable(memprofiler_gui
        src/main.cpp
)

target_include_directories(memprofiler_gui PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_SOURCE_DIR}/lib/include
)

target_link_libraries(memprofiler_gui PRIVATE
        Qt6::Core
        Qt6::Network
        MemProfilerLib
)

# --- Ejecutable del servidor ---
add_executable(memprofiler_server
        src/main_server.cpp
        src/ProfilerServer.cpp
)

target_include_directories(memprofiler_server PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_SOURCE_DIR}/lib/include
)

target_link_libraries(memprofiler_server PRIVATE
        Qt6::Core
        Qt6::Network
        MemProfilerLib
        ws2_32 # Winsock
)



