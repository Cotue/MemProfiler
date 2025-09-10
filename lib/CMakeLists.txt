# Crear la librería interna MemProfilerLib
add_library(MemProfilerLib
        src/MemProfiler.cpp
        src/ProfilerReporter.cpp
)

# Incluir headers
target_include_directories(MemProfilerLib PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Opcional: si alguna librería externa se agrega, linkear aquí
# target_link_libraries(MemProfilerLib PRIVATE <lib_externa>)


