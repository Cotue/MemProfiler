cmake_minimum_required(VERSION 3.16)
project(MemProfilerGUI)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Ruta de instalación de Qt
set(CMAKE_PREFIX_PATH "C:/Qt/6.9.2/mingw_64")

# Buscar los módulos necesarios de Qt
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Network Charts)

qt_standard_project_setup()

# Incluir directorios
include_directories(
        include
        ${CMAKE_SOURCE_DIR}/include
)

# Archivos fuente y headers del GUI
set(SOURCES
        src/main.cpp
        src/ProfilerServer.cpp
        src/StatsWidget.cpp
        src/ExportPDF.cpp# <-- ✅ Nuevo widget agregado
)

set(HEADERS
        include/ProfilerServer.h
        include/StatsWidget.h
        include/ExportPDF.h# <-- ✅ Nuevo header agregado
)

# Crear ejecutable
add_executable(memprofiler_gui
        ${SOURCES}
        ${HEADERS}
)

target_link_libraries(memprofiler_gui PRIVATE
        MemProfilerLib
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        Qt6::Network
        Qt6::Charts
        ws2_32
)

# Activar el sistema de meta-objetos de Qt (MOC)
set_target_properties(memprofiler_gui PROPERTIES AUTOMOC ON)











