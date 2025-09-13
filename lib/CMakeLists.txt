# Crear la librería estática o compartida
add_library(MemProfilerLib
        src/MemProfiler.cpp
        src/ProfilerReporter.cpp
)

# Incluir headers públicos y privados
target_include_directories(MemProfilerLib
        PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Si más adelante usamos JSON externo (ej. nlohmann/json), lo linkeamos aquí
# target_link_libraries(MemProfilerLib PRIVATE nlohmann_json::nlohmann_json)



