cmake_minimum_required(VERSION 4.0.0)

project(kokaGL LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_CXX_FLAGS "-g -O2")
set(CMAKE_C_FLAGS "-g -O2")

# Development builds keep debug info; -DCMAKE_BUILD_TYPE=Release uses CMake's
# optimized, no-debug-info flags instead.
if(NOT CMAKE_BUILD_TYPE STREQUAL "Release")
    set(CMAKE_CXX_FLAGS "-g -O2")
    set(CMAKE_C_FLAGS "-g -O2")
endif()

# Uses git describe to set a version variable.
set(KOKAGL_VERSION "unknown")
find_package(Git)
if (Git_FOUND)
    execute_process(
        COMMAND ${GIT_EXECUTABLE} describe --tags --always --dirty
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        OUTPUT_VARIABLE KOKAGL_VERSION
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )
endif()
set(KOKAGL_RELEASE_DIR "kokaGL-${KOKAGL_VERSION}")

find_package(SDL3 REQUIRED CONFIG)

add_library(metal-cpp INTERFACE)
target_include_directories(metal-cpp INTERFACE
    extern
    ${CMAKE_SOURCE_DIR}   # for includes written as "extern/Metal/Metal.hpp"
)
target_link_libraries(metal-cpp INTERFACE
    "-framework Foundation"
    "-framework Metal"
    "-framework QuartzCore"
)

add_library(imgui STATIC
    extern/imgui/imgui.cpp
    extern/imgui/imgui_draw.cpp
    extern/imgui/imgui_tables.cpp
    extern/imgui/imgui_widgets.cpp
    extern/imgui/imgui_demo.cpp
    extern/imgui/backends/imgui_impl_sdl3.cpp
    extern/imgui/backends/imgui_impl_sdlrenderer3.cpp
)
target_include_directories(imgui PUBLIC extern/imgui extern/imgui/backends)
target_link_libraries(imgui PUBLIC SDL3::SDL3)

add_library(simdjson STATIC
    extern/simdjson/simdjson.cpp
)
target_include_directories(simdjson PUBLIC extern/simdjson)

add_library(fastgltf STATIC
    extern/fastgltf/src/fastgltf.cpp
    extern/fastgltf/src/base64.cpp
	extern/fastgltf/src/io.cpp
)
target_include_directories(fastgltf PUBLIC extern)
target_link_libraries(fastgltf PRIVATE simdjson)

add_library(stb_img STATIC
    extern/stb/stb.cpp
)
target_include_directories(stb_img PUBLIC extern)

add_executable(kokaGL)
target_sources(kokaGL PRIVATE
    src/main.cpp
    src/window/window.cpp
    # src/window/input.cpp
    # src/window/ui.cpp
    src/math/transform.cpp
    src/engine/parsers/gltf.cpp
    src/engine/parsers/png.cpp
    src/engine/runtime/framepacer.cpp
    src/engine/scene/camera.cpp
    src/engine/scene/model.cpp
    src/engine/scene/gizmo.cpp
    src/engine/scene/lamp.cpp
    src/engine/scene/scene.cpp
    src/metal/instance.cpp
    src/metal/renderer.cpp
)
target_compile_features(kokaGL PRIVATE cxx_std_23)
target_include_directories(kokaGL PRIVATE
    src
)
target_link_libraries(kokaGL PRIVATE
    SDL3::SDL3
    imgui
    fastgltf
    stb_img
    metal-cpp
)
set_target_properties(kokaGL PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY $<1:${CMAKE_SOURCE_DIR}>
)

# Installation
install(TARGETS kokaGL DESTINATION ${KOKAGL_RELEASE_DIR})
install(DIRECTORY shaders DESTINATION ${KOKAGL_RELEASE_DIR})
install(DIRECTORY data DESTINATION ${KOKAGL_RELEASE_DIR})
install(DIRECTORY assets DESTINATION ${KOKAGL_RELEASE_DIR})

# Messages
message(STATUS "kokaGL version: ${KOKAGL_VERSION}")