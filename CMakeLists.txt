cmake_minimum_required(VERSION 4.0.0)

# Bullshit you have to do for Windows 
if(CMAKE_HOST_WIN32  AND DEFINED ENV{VCPKG_ROOT} AND NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    set(CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake")
endif()

project(kokaGL VERSION 1.0.0 LANGUAGES C CXX)

if(APPLE)
    enable_language(OBJCXX)
    set(CMAKE_OBJCXX_STANDARD 23)
    set(CMAKE_OBJCXX_STANDARD_REQUIRED ON)
endif()

set(CMAKE_CXX_STANDARD 23)  
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE STREQUAL "Release")
    set(CMAKE_CXX_FLAGS "-g -O2")
    set(CMAKE_C_FLAGS "-g -O2")
endif()

# Uses git describe to set a version suffix.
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

if(APPLE)
    add_library(metal-cpp INTERFACE)
    target_include_directories(metal-cpp INTERFACE
        third_party
        ${CMAKE_SOURCE_DIR}
    )
    target_link_libraries(metal-cpp INTERFACE
        "-framework Foundation"
        "-framework Metal"
        "-framework QuartzCore"
    )
else()
    add_library(glad STATIC
        third_party/glad/src/glad.c
    )
    target_include_directories(glad PUBLIC third_party)
    target_link_libraries(glad PUBLIC ${CMAKE_DL_LIBS})
endif()

add_library(stb_img STATIC
    third_party/stb/stb.cpp
)
target_include_directories(stb_img PUBLIC third_party)

set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_X11 OFF CACHE BOOL "" FORCE)

add_subdirectory(third_party/SDL3)

add_library(imgui STATIC
    third_party/imgui/imgui.cpp
    third_party/imgui/imgui_draw.cpp
    third_party/imgui/imgui_tables.cpp
    third_party/imgui/imgui_widgets.cpp
    third_party/imgui/imgui_demo.cpp
    third_party/imgui/backends/imgui_impl_sdl3.cpp
)
target_include_directories(imgui PUBLIC third_party/imgui)
target_include_directories(imgui PUBLIC third_party/imgui/backends)
target_link_libraries(imgui PUBLIC SDL3::SDL3)

if(APPLE)
    target_sources(imgui PRIVATE third_party/imgui/backends/imgui_impl_metal.mm)
    target_compile_definitions(imgui PUBLIC IMGUI_IMPL_METAL_CPP)
    target_link_libraries(imgui PUBLIC metal-cpp)
else()
    target_sources(imgui PRIVATE third_party/imgui/backends/imgui_impl_opengl3.cpp)
    target_link_libraries(imgui PUBLIC glad)
endif()

add_library(simdjson STATIC
    third_party/simdjson/simdjson.cpp
)
target_include_directories(simdjson PUBLIC third_party/simdjson)

add_library(fastgltf STATIC
    third_party/fastgltf/src/fastgltf.cpp
    third_party/fastgltf/src/base64.cpp
	third_party/fastgltf/src/io.cpp
)
target_include_directories(fastgltf PUBLIC third_party)
target_link_libraries(fastgltf PRIVATE simdjson)

# KokaGL

add_executable(kokaGL)

# add_subdirectory(third_party/box3d/src)
# target_link_libraries(kokaGL PUBLIC box3d)

target_sources(kokaGL PRIVATE
    src/main.cpp
    src/window/event.cpp
    src/window/window.cpp
    src/window/input.cpp
    src/math/transform.cpp
    src/engine/parsers/gltf.cpp
    src/engine/parsers/png.cpp
    src/engine/scene/camera.cpp
    src/engine/scene/model.cpp
    src/engine/scene/billboard.cpp
    src/engine/scene/lamp.cpp
    src/engine/scene/scene.cpp
    src/engine/runtime/framepacer.cpp
    # src/engine/runtime/messagebuffer.cpp
    # src/engine/runtime/texturecache.cpp
    # src/engine/runtime/slotmap.cpp
    # src/engine/renderer/renderinterface.cpp
    src/engine/renderer/ui.cpp
)

if(APPLE)
    target_sources(kokaGL PRIVATE
        src/engine/renderer/metal/metalrenderer.cpp
        src/engine/renderer/metal/context/instance.cpp
        src/engine/renderer/metal/context/surface.cpp
        src/engine/renderer/metal/pass/renderpass.cpp
        src/engine/renderer/metal/pass/depthattachment.cpp
        src/engine/renderer/metal/resources/buffer.cpp
        src/engine/renderer/metal/resources/texture.cpp
        src/engine/renderer/metal/state/pipeline.cpp
        src/engine/renderer/metal/state/sampler.cpp
        src/engine/renderer/metal/state/shader.cpp
        src/engine/renderer/metal/state/depthstencil.cpp
    )
    target_link_libraries(kokaGL PRIVATE metal-cpp)

    target_compile_definitions(kokaGL PRIVATE GLM_FORCE_DEPTH_ZERO_TO_ONE)

    # IOS Bundle Configuration
    if(IOS)
    set(IOS_BUNDLE_RESOURCES
        "${CMAKE_CURRENT_SOURCE_DIR}/load"
        "${CMAKE_CURRENT_SOURCE_DIR}/assets"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders"
    )
    target_sources(kokaGL PRIVATE ${IOS_BUNDLE_RESOURCES})

    # Copies assets to root of 
    set_source_files_properties(${IOS_BUNDLE_RESOURCES} PROPERTIES
        MACOSX_PACKAGE_LOCATION "."
    )
    set_target_properties(kokaGL PROPERTIES
        MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/platform/ios/Info.plist"
        XCODE_ATTRIBUTE_TARGETED_DEVICE_FAMILY "1,2"
    )
    endif()
else()
    target_sources(kokaGL PRIVATE
        src/engine/renderer/opengl/openglrenderer.cpp
        src/engine/renderer/opengl/instance.cpp
        src/engine/renderer/opengl/texturemap.cpp
        src/engine/renderer/opengl/buffers/vao.cpp
        src/engine/renderer/opengl/buffers/vbo.cpp
        src/engine/renderer/opengl/buffers/ebo.cpp
        src/engine/renderer/opengl/buffers/ubo.cpp
        src/engine/renderer/opengl/buffers/fbo.cpp
        src/engine/renderer/opengl/resources/texture.cpp
        src/engine/renderer/opengl/resources/shader.cpp
        src/engine/renderer/opengl/resources/viewport.cpp
        src/engine/renderer/opengl/drawable/mesh.cpp
        src/engine/renderer/opengl/drawable/billboard.cpp
        src/engine/renderer/opengl/drawable/framebuffer.cpp
    )
    target_link_libraries(kokaGL PRIVATE glad)
endif()

target_compile_features(kokaGL PRIVATE cxx_std_23)
target_include_directories(kokaGL PRIVATE
    src
)
target_link_libraries(kokaGL PRIVATE
    SDL3::SDL3
    imgui
    fastgltf
    stb_img
)

if(NOT IOS)
    set_target_properties(kokaGL PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY $<1:${CMAKE_SOURCE_DIR}>)
endif()

# Installation
install(TARGETS kokaGL DESTINATION ${KOKAGL_RELEASE_DIR})
install(DIRECTORY shaders DESTINATION ${KOKAGL_RELEASE_DIR})
install(DIRECTORY load DESTINATION ${KOKAGL_RELEASE_DIR})
install(DIRECTORY assets DESTINATION ${KOKAGL_RELEASE_DIR})

# Messages
message(STATUS "kokaGL version: ${KOKAGL_VERSION}")
