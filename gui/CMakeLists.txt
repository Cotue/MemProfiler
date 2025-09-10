cmake_minimum_required(VERSION 3.20)
project(memprofiler_gui LANGUAGES CXX)

# Estándar C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Buscar Qt6 con todos los módulos que usarás
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Network Charts)

# Archivos fuente de la GUI
set(SOURCES
        src/main.cpp
        src/ProfilerServer.cpp
)

# Crear ejecutable
add_executable(memprofiler_gui ${SOURCES})

# Incluir headers
target_include_directories(memprofiler_gui PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Linkear con Qt6
target_link_libraries(memprofiler_gui PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        Qt6::Network
        Qt6::Charts
)

# Linkear con la librería interna
target_link_libraries(memprofiler_gui PRIVATE MemProfilerLib)

# Habilitar MOC, UIC y RCC si usas archivos .ui o señales/slots de Qt
qt_standard_project_setup()



