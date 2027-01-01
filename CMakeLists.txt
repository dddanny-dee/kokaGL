cmake_minimum_required(VERSION 4.0.0)

# Bullshit you have to do for Windows 
if(CMAKE_HOST_WIN32  AND DEFINED ENV{VCPKG_ROOT} AND NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    set(CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake")
endif()

project(ProgressR VERSION 1.0.0 LANGUAGES C CXX)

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
set(PROGRESSR_VERSION "unknown")
find_package(Git)
if (Git_FOUND)
    execute_process(
        COMMAND ${GIT_EXECUTABLE} describe --tags --always --dirty
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        OUTPUT_VARIABLE PROGRESSR_VERSION
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )
endif()
set(PROGRESSR_RELEASE_DIR "ProgressR-${PROGRESSR_VERSION}")

if(APPLE)
    add_library(metal-cpp INTERFACE)
    target_include_directories(metal-cpp INTERFACE
        metal-backend/third_party
        ${CMAKE_SOURCE_DIR}
    )
    target_link_libraries(metal-cpp INTERFACE
        "-framework Foundation"
        "-framework Metal"
        "-framework QuartzCore"
    )
else()
    add_library(glad STATIC
        opengl-backend/third_party/glad/src/glad.c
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

# ProgressR

add_executable(ProgressR)

# add_subdirectory(third_party/box3d/src)
# target_link_libraries(ProgressR PUBLIC box3d)

target_sources(ProgressR PRIVATE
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
    src/renderer/ui.cpp
)

if(APPLE)
    target_sources(ProgressR PRIVATE
        metal-backend/src/metalrenderer.cpp
        metal-backend/src/context/instance.cpp
        metal-backend/src/context/surface.cpp
        metal-backend/src/pass/renderpass.cpp
        metal-backend/src/pass/depthattachment.cpp
        metal-backend/src/resources/buffer.cpp
        metal-backend/src/resources/texture.cpp
        metal-backend/src/state/pipeline.cpp
        metal-backend/src/state/sampler.cpp
        metal-backend/src/state/shader.cpp
        metal-backend/src/state/depthstencil.cpp
    )
    target_link_libraries(ProgressR PRIVATE metal-cpp)

    target_compile_definitions(ProgressR PRIVATE GLM_FORCE_DEPTH_ZERO_TO_ONE)

    # IOS Bundle Configuration
    if(IOS)
    set(IOS_BUNDLE_RESOURCES
        "${CMAKE_CURRENT_SOURCE_DIR}/load"
        "${CMAKE_CURRENT_SOURCE_DIR}/assets"
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders"
    )
    target_sources(ProgressR PRIVATE ${IOS_BUNDLE_RESOURCES})

    # Copies assets to root of 
    set_source_files_properties(${IOS_BUNDLE_RESOURCES} PROPERTIES
        MACOSX_PACKAGE_LOCATION "."
    )
    set_target_properties(ProgressR PROPERTIES
        MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_SOURCE_DIR}/platform/ios/Info.plist"
        XCODE_ATTRIBUTE_TARGETED_DEVICE_FAMILY "1,2"
    )
    endif()
else()
    target_sources(ProgressR PRIVATE
        opengl-backend/src/openglrenderer.cpp
        opengl-backend/src/instance.cpp
        opengl-backend/src/texturemap.cpp
        opengl-backend/src/buffers/vao.cpp
        opengl-backend/src/buffers/vbo.cpp
        opengl-backend/src/buffers/ebo.cpp
        opengl-backend/src/buffers/ubo.cpp
        opengl-backend/src/buffers/fbo.cpp
        opengl-backend/src/resources/texture.cpp
        opengl-backend/src/resources/shader.cpp
        opengl-backend/src/resources/viewport.cpp
        opengl-backend/src/drawable/mesh.cpp
        opengl-backend/src/drawable/billboard.cpp
        opengl-backend/src/drawable/framebuffer.cpp
    )
    target_link_libraries(ProgressR PRIVATE glad)
endif()

target_compile_features(ProgressR PRIVATE cxx_std_23)
target_include_directories(ProgressR PRIVATE
    src
)
target_link_libraries(ProgressR PRIVATE
    SDL3::SDL3
    imgui
    fastgltf
    stb_img
)

if(NOT IOS)
    set_target_properties(ProgressR PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY $<1:${CMAKE_SOURCE_DIR}>)
endif()

# Installation
install(TARGETS ProgressR DESTINATION ${PROGRESSR_RELEASE_DIR})
install(DIRECTORY shaders DESTINATION ${PROGRESSR_RELEASE_DIR})
install(DIRECTORY load DESTINATION ${PROGRESSR_RELEASE_DIR})
install(DIRECTORY assets DESTINATION ${PROGRESSR_RELEASE_DIR})

# Messages
message(STATUS "ProgressR version: ${PROGRESSR_VERSION}")
