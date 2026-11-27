cmake_minimum_required (VERSION 3.2)

# Project name
project (NekoProject)

# Set C++ standard for the project
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Create global variable (project-level) to store output directory
set(NEKO_BIN_OUTPUT_DIR "${CMAKE_BINARY_DIR}/Bin/")

set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Log directory at configuration-time
message("[${CMAKE_PROJECT_NAME}]: Output directory: ${NEKO_BIN_OUTPUT_DIR}")

# Set output directory for compiled libs and exe (project-level)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${NEKO_BIN_OUTPUT_DIR}/Libs")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${NEKO_BIN_OUTPUT_DIR}/Libs")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${NEKO_BIN_OUTPUT_DIR}")

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

message(STATUS "Adding external Libraries...")
message("")

# Include Fetch system
include(FetchContent)
# Flesh out the FetchContent module to be more verbose about what it's doing
Set(FETCHCONTENT_QUIET FALSE)

# ============================================================================
# Volk + Vulkan headers
# ============================================================================

if(EXISTS "${CMAKE_SOURCE_DIR}/Libraries/Volk/CMakeLists.txt")
    message(STATUS "Using local Volk")
    add_subdirectory(${CMAKE_SOURCE_DIR}/Libraries/Volk ${CMAKE_BINARY_DIR}/Volk)
else()
    message(STATUS "Fetching Volk...")
    FetchContent_Declare(
        volk
        GIT_REPOSITORY https://github.com/zeux/volk.git
        GIT_TAG        master
        GIT_SHALLOW TRUE
        GIT_PROGRESS TRUE
        SOURCE_DIR     "${CMAKE_SOURCE_DIR}/Libraries/Volk"
    )
    FetchContent_MakeAvailable(volk)
endif()

find_package(Vulkan REQUIRED) # headers seulement

# ============================================================================
# SDL2 and SDL2_image
# ============================================================================

message(STATUS "================================================================================")
message(STATUS "SDL2")

set(SDL2_SOURCE "${CMAKE_SOURCE_DIR}/Libraries/SDL2")
set(SDL2_IMAGE_SOURCE "${CMAKE_SOURCE_DIR}/Libraries/SDL2_image")

if(NOT EXISTS "${SDL2_SOURCE}/CMakeLists.txt")
    FetchContent_Declare(
            SDL2
            GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
            GIT_TAG release-2.26.3
            GIT_SHALLOW TRUE
            GIT_PROGRESS TRUE
            SOURCE_DIR "${CMAKE_SOURCE_DIR}/Libraries/SDL2"
    )
    FetchContent_MakeAvailable(SDL2)
else()
    message(STATUS "Using local SDL2")
    add_subdirectory(${SDL2_SOURCE} ${CMAKE_BINARY_DIR}/SDL2)
endif()

message(STATUS "================================================================================")
message(STATUS "SDL2_image")

# START ADDITION
set(SDL2IMAGE_INSTALL OFF)
set(BUILD_SHARED_LIBS FALSE)
set(BUILD_TESTING OFF CACHE BOOL "" FORCE)

set(SDL2IMAGE_TESTS OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_SAMPLES OFF CACHE BOOL "" FORCE)

set(SDL2IMAGE_INSTALL OFF CACHE BOOL "" FORCE)

set(SDL2IMAGE_AVIF OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_JXL OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_JPG OFF CACHE BOOL "" FORCE)

# Disable formats we don't need to speed up build times and reduce dependencies
set(SDL2IMAGE_TIF OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_WEBP OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_AVIF OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_JXL OFF CACHE BOOL "" FORCE)
# END ADDITION

if(NOT EXISTS "${SDL2_IMAGE_SOURCE}/CMakeLists.txt")
    FetchContent_Declare(
            SDL2_image
            GIT_REPOSITORY https://github.com/libsdl-org/SDL_image.git
            GIT_TAG release-2.8.2
            GIT_SHALLOW TRUE
            GIT_PROGRESS TRUE
            SOURCE_DIR "${CMAKE_SOURCE_DIR}/Libraries/SDL2_image"
    )

    FetchContent_MakeAvailable(SDL2_image)
  else()
    message(STATUS "Using local SDL2_image")
    add_subdirectory(${SDL2_IMAGE_SOURCE} ${CMAKE_BINARY_DIR}/SDL2_image)
endif()

# ============================================================================
# ImGUI
# ============================================================================
message(STATUS "================================================================================")
message(STATUS "IMGUI")

find_package(OpenGL REQUIRED)

set(IMGUI_DIR "${CMAKE_SOURCE_DIR}/Libraries/ImGui")
set(IMGUI_BACKENDS_DIR "${CMAKE_SOURCE_DIR}/Libraries/ImGui/backends")

file(GLOB IMGUI_CONTENTS ${IMGUI_DIR}/*)
list(LENGTH IMGUI_CONTENTS IMGUI_CONTENT_COUNT)

# Check if ImGui folder is empty
if(NOT EXISTS ${IMGUI_DIR} OR IMGUI_CONTENT_COUNT EQUAL 0)
    message(STATUS "Fetching ImGui...")
    FetchContent_Declare(
        imgui
        GIT_REPOSITORY https://github.com/ocornut/imgui
        GIT_TAG docking
        SOURCE_DIR ${IMGUI_DIR}
    )
    FetchContent_MakeAvailable(imgui)

    if(NOT imgui_POPULATED)
        message(FATAL_ERROR "ImGui failed to populate")
    endif()
else()
    message(STATUS "Using local ImGui")
endif()

add_library(imgui STATIC
     ${CMAKE_SOURCE_DIR}/Libraries/ImGui/imgui.cpp
     ${CMAKE_SOURCE_DIR}/Libraries/ImGui/imgui_draw.cpp
     ${CMAKE_SOURCE_DIR}/Libraries/ImGui/imgui_tables.cpp
     ${CMAKE_SOURCE_DIR}/Libraries/ImGui/imgui_widgets.cpp
     ${CMAKE_SOURCE_DIR}/Libraries/ImGui/imgui_demo.cpp

    ${CMAKE_SOURCE_DIR}/Libraries/ImGui/backends/imgui_impl_sdl2.cpp
    ${CMAKE_SOURCE_DIR}/Libraries/ImGui/backends/imgui_impl_vulkan.cpp
)

target_include_directories(imgui PUBLIC
    ${CMAKE_SOURCE_DIR}/Libraries/ImGui
    ${CMAKE_SOURCE_DIR}/Libraries/ImGui/backends
)

target_link_libraries(imgui PUBLIC Vulkan::Vulkan SDL2::SDL2)

# Definitions for ImGui
target_compile_definitions(imgui
    PUBLIC
        IMGUI_IMPL_VULKAN_LOADER_GLAD
)

message(STATUS "ImGui created successfully")
message(STATUS "================================================================================")
message("")

# ============================================================================
# Math Library
# ============================================================================

set(MATH_LIBRARY "${CMAKE_SOURCE_DIR}/Libraries/Math")

set(TOOLBOX_BUILD_TESTS   OFF CACHE BOOL "" FORCE)
set(TOOLBOX_FETCH_GTEST   OFF CACHE BOOL "" FORCE)
set(TOOLBOX_INTEG_GLM     OFF CACHE BOOL "" FORCE)

if(NOT EXISTS "${MATH_LIBRARY}/CMakeLists.txt")
    FetchContent_Declare(
            Math
            GIT_REPOSITORY https://github.com/NekoNickNameNiko/NekoToolbox.git
            GIT_TAG v1
            GIT_SHALLOW TRUE
            GIT_PROGRESS TRUE
            SOURCE_DIR "${CMAKE_SOURCE_DIR}/Libraries/Math"
    )
    FetchContent_MakeAvailable(Math)
else()
    message(STATUS "Using local Math")
    add_subdirectory(${MATH_LIBRARY} ${CMAKE_BINARY_DIR}/Math)
endif()

# ============================================================================
# CPP Trace - Debug system
# ============================================================================
message(STATUS "================================================================================")
message(STATUS "CPP TRACE")

set(CPP_TRACE "${CMAKE_SOURCE_DIR}/Libraries/CppTrace")

set(CPP_TRACE_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(CPP_TRACE_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(CPP_TRACE_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(CPP_TRACE_INSTALL OFF CACHE BOOL "" FORCE)

if(NOT EXISTS "${CPP_TRACE}/CMakeLists.txt")
    message(STATUS "Fetching CPP Trace...")
    FetchContent_Declare(
        cpptrace
        GIT_REPOSITORY https://github.com/jeremy-rifkin/cpptrace
        GIT_TAG v1.0.4
        SOURCE_DIR ${CMAKE_SOURCE_DIR}/Libraries/CppTrace
    )
    FetchContent_MakeAvailable(cpptrace)
else()
    message(STATUS "Using local CPP Trace")
    add_subdirectory(${CMAKE_SOURCE_DIR}/Libraries/CppTrace ${CMAKE_BINARY_DIR}/CppTrace EXCLUDE_FROM_ALL)
endif()

message(STATUS "CPP Trace created successfully")
message(STATUS "================================================================================")
message("")

# ============================================================================
# System Engine Library (Core)
# ============================================================================

# Create Convenience Interface for All Dependencies
add_library(third_party INTERFACE)

target_include_directories(third_party SYSTEM INTERFACE
    ${CMAKE_SOURCE_DIR}/Libraries/SDL2/include
    ${CMAKE_SOURCE_DIR}/Libraries/SDL2_image/include
    ${CMAKE_SOURCE_DIR}/Libraries/Math/Source/include
    ${CMAKE_SOURCE_DIR}/Libraries/CppTrace/include
    ${CMAKE_SOURCE_DIR}/Libraries/Volk
    ${CMAKE_SOURCE_DIR}/Libraries
)

target_link_libraries(third_party INTERFACE
    Toolbox
    volk
    SDL2::SDL2
    SDL2_image
    cpptrace::cpptrace
)

# Enable clang-tidy if available
find_program(CLANG_TIDY_EXE NAMES clang-tidy)

if(CLANG_TIDY_EXE)
    set(CMAKE_CXX_CLANG_TIDY
        ${CLANG_TIDY_EXE};
        --config-file=${CMAKE_SOURCE_DIR}/.clang-tidy)
endif()

# Engine project
message("")
message(STATUS "Adding Engine project...")
add_subdirectory(NekoEngine)

message("")
message(STATUS "Adding Engine Editor project...")
add_subdirectory(NekoEngineEditor)

# Final Log
message(STATUS "")
message(STATUS "================================================================================")
message(STATUS "${PROJECT_NAME} Configuration Complete")
message(STATUS "================================================================================")
message(STATUS "Build Directory: ${NEKO_BIN_OUTPUT_DIR}")
message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "Compiler: ${CMAKE_CXX_COMPILER_ID}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "================================================================================")
message(STATUS "")