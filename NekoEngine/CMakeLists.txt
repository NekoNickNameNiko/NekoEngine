# Sources
file(GLOB_RECURSE NEKO_ENGINE_SOURCES CONFIGURE_DEPENDS 
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/*.cpp"
)

file(GLOB_RECURSE NEKO_ENGINE_HEADERS CONFIGURE_DEPENDS 
    "${CMAKE_CURRENT_SOURCE_DIR}/Include/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/Include/*.inl"
)
# Project executable
add_library(NekoEngine SHARED    
    ${NEKO_ENGINE_SOURCES}
    ${NEKO_ENGINE_HEADERS})

# Include directories
target_include_directories(NekoEngine PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/Include"
    "${CMAKE_CURRENT_SOURCE_DIR}/Include/Renderer"
)

target_include_directories(NekoEngine PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Src"
)

target_precompile_headers(NekoEngine PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/Include/pch.h")

target_compile_options(NekoEngine PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/Zi>        # Windows
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-g>  # Linux/Mac
)

# Link third-party libraries
target_link_libraries(NekoEngine PUBLIC third_party)
target_compile_definitions(NekoEngine PRIVATE ENGINE_EXPORTS)

# Ensure import library is always generated
set_target_properties(NekoEngine PROPERTIES
    WINDOWS_EXPORT_ALL_SYMBOLS ON
)
add_custom_target(copy_assets
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/Assets ${NEKO_BIN_OUTPUT_DIR}/Assets
)
add_dependencies(NekoEngine copy_assets)