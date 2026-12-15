# ---------------------------------------------------------------------------
# Sources
# ---------------------------------------------------------------------------
file(GLOB_RECURSE NEKO_ENGINE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/*.cpp"
)

file(GLOB_RECURSE NEKO_ENGINE_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Include/*.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/Include/*.inl"
)

# ---------------------------------------------------------------------------
# Engine shared library
# ---------------------------------------------------------------------------
add_library(NekoEngine SHARED
    ${NEKO_ENGINE_SOURCES}
    ${NEKO_ENGINE_HEADERS}
)

target_include_directories(NekoEngine
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/Include"
        "${CMAKE_CURRENT_SOURCE_DIR}/Include/Renderer"
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/Source"   # was "Src", which doesn't exist
)

target_compile_features(NekoEngine PUBLIC cxx_std_20)  # adjust to your standard

target_compile_options(NekoEngine PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/Zi>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-g>
)

target_link_libraries(NekoEngine PUBLIC third_party)

target_compile_definitions(NekoEngine PRIVATE ENGINE_EXPORTS)

# Ensure the import library (.lib) is generated on Windows
set_target_properties(NekoEngine PROPERTIES
    WINDOWS_EXPORT_ALL_SYMBOLS ON
)

# ---------------------------------------------------------------------------
# Shader compilation (GLSL -> SPIR-V)
# ---------------------------------------------------------------------------
find_program(GLSL_VALIDATOR
    NAMES glslangValidator
    HINTS ENV VULKAN_SDK
    PATH_SUFFIXES Bin Bin32 bin
)

if(NOT GLSL_VALIDATOR)
    message(FATAL_ERROR "glslangValidator not found! Check your Vulkan SDK installation.")
endif()

message(STATUS "GLSL Validator: ${GLSL_VALIDATOR}")

set(SHADER_SRC_DIR "${CMAKE_SOURCE_DIR}/Assets/Shaders")
set(SHADER_OUT_DIR "${NEKO_BIN_OUTPUT_DIR}/Assets/Shaders")

file(GLOB_RECURSE GLSL_SOURCE_FILES CONFIGURE_DEPENDS
    "${SHADER_SRC_DIR}/*.vert"
    "${SHADER_SRC_DIR}/*.frag"
    "${SHADER_SRC_DIR}/*.comp"
    "${SHADER_SRC_DIR}/*.geom"
    "${SHADER_SRC_DIR}/*.tesc"
    "${SHADER_SRC_DIR}/*.tese"
)

set(SPIRV_BINARY_FILES "")

foreach(GLSL IN LISTS GLSL_SOURCE_FILES)
    # Keep the sub-folder structure so same-named shaders can't collide
    file(RELATIVE_PATH REL_PATH "${SHADER_SRC_DIR}" "${GLSL}")
    set(SPIRV "${SHADER_OUT_DIR}/${REL_PATH}.spv")
    get_filename_component(SPIRV_DIR "${SPIRV}" DIRECTORY)

    add_custom_command(
        OUTPUT "${SPIRV}"
        COMMAND "${CMAKE_COMMAND}" -E make_directory "${SPIRV_DIR}"
        COMMAND "${GLSL_VALIDATOR}" -V "${GLSL}" -o "${SPIRV}"
        DEPENDS "${GLSL}"
        COMMENT "Compiling shader ${REL_PATH}"
        VERBATIM
    )

    list(APPEND SPIRV_BINARY_FILES "${SPIRV}")
endforeach()

add_custom_target(Shaders DEPENDS ${SPIRV_BINARY_FILES})

# ---------------------------------------------------------------------------
# Asset copy
# ---------------------------------------------------------------------------
add_custom_target(copy_assets
    COMMAND "${CMAKE_COMMAND}" -E copy_directory
            "${CMAKE_SOURCE_DIR}/Assets"
            "${NEKO_BIN_OUTPUT_DIR}/Assets"
    COMMENT "Copying assets"
)

# Copy raw assets first, then compile shaders into the output folder
add_dependencies(Shaders copy_assets)
add_dependencies(NekoEngine Shaders)