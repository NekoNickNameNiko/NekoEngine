# Project executable
add_executable(NekoEngineEditor)

# Sources
file(GLOB_RECURSE NEKO_ENGINE_EDITOR_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/*.cpp"
)

# Sources
file(GLOB_RECURSE NEKO_ENGINE_EDITOR_HEADERS
    "${CMAKE_CURRENT_SOURCE_DIR}/Include/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/Include/*.hpp"
)

target_sources(NekoEngineEditor PRIVATE ${NEKO_ENGINE_EDITOR_SOURCES} ${NEKO_ENGINE_EDITOR_HEADERS})
target_precompile_headers(NekoEngineEditor PRIVATE "Include/pch.h")

set(buildDirectory NEKO_BIN_OUTPUT_DIR)
# Include directories
target_include_directories(NekoEngineEditor PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/Source/Include
    ${CMAKE_SOURCE_DIR}/Libraries/ImGui
    ${CMAKE_SOURCE_DIR}/Libraries/ImGui/backends
)

target_link_libraries(NekoEngineEditor PRIVATE
    NekoEngine
    third_party
    imgui
)