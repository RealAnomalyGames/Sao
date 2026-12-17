
cmake_minimum_required(VERSION 3.16)

project(Sao1X
    VERSION 0.3.0
    DESCRIPTION "Sao-1X Game Engine"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)
include(FetchContent)

# SDL2
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_TEST OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    SDL2
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-2.30.11
    GIT_SHALLOW TRUE
)

set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
FetchContent_MakeAvailable(SDL2)

# SDL2_image configuration
# Build static to match the existing SDL2 static library.

set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

set(SDL2IMAGE_VENDORED ON CACHE BOOL "" FORCE)
set(SDL2IMAGE_INSTALL OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_SAMPLES OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_TESTS OFF CACHE BOOL "" FORCE)

# Supported formats
set(SDL2IMAGE_BMP ON CACHE BOOL "" FORCE)
set(SDL2IMAGE_PNG ON CACHE BOOL "" FORCE)
set(SDL2IMAGE_PNG_SAVE ON CACHE BOOL "" FORCE)

# Avoid unnecessary image dependencies
set(SDL2IMAGE_AVIF OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_GIF OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_JPG OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_JXL OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_LBM OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_PCX OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_PNM OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_QOI OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_SVG OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_TGA OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_TIF OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_WEBP OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_XCF OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_XPM OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_XV OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    SDL2_image
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_image.git
    GIT_TAG release-2.8.8
    GIT_SHALLOW TRUE
    GIT_SUBMODULES_RECURSE TRUE
)

FetchContent_MakeAvailable(SDL2_image)

# SDL2_mixer configuration
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

set(SDL2MIXER_INSTALL OFF CACHE BOOL "" FORCE)
set(SDL2MIXER_SAMPLES OFF CACHE BOOL "" FORCE)
set(SDL2MIXER_VENDORED ON CACHE BOOL "" FORCE)

# Required audio formats
set(SDL2MIXER_WAVE ON CACHE BOOL "" FORCE)
set(SDL2MIXER_MP3 ON CACHE BOOL "" FORCE)
set(SDL2MIXER_MP3_MINIMP3 ON CACHE BOOL "" FORCE)
set(SDL2MIXER_VORBIS "STB" CACHE STRING "" FORCE)

# Disable unrelated formats and features
set(SDL2MIXER_FLAC OFF CACHE BOOL "" FORCE)
set(SDL2MIXER_GME OFF CACHE BOOL "" FORCE)
set(SDL2MIXER_MOD OFF CACHE BOOL "" FORCE)
set(SDL2MIXER_MIDI OFF CACHE BOOL "" FORCE)
set(SDL2MIXER_OPUS OFF CACHE BOOL "" FORCE)
set(SDL2MIXER_WAVPACK OFF CACHE BOOL "" FORCE)
set(SDL2MIXER_CMD OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    SDL2_mixer
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_mixer.git
    GIT_TAG release-2.8.1
    GIT_SHALLOW TRUE
    GIT_SUBMODULES_RECURSE TRUE
)

FetchContent_MakeAvailable(SDL2_mixer)

# OpenGL
find_package(OpenGL REQUIRED)

# Engine library
add_library(sao_engine STATIC
    engine/src/core/engine.cpp
    engine/src/platform/window.cpp
    engine/src/platform/application.cpp
    engine/src/platform/input.cpp
    
    engine/src/graphics/renderer2d.cpp
    engine/src/graphics/texture.cpp
    engine/src/graphics/camera2d.cpp

    engine/src/scene/transform.cpp
    engine/src/scene/component.cpp
    engine/src/scene/game_object.cpp
    engine/src/scene/scene.cpp
    engine/src/scene/scene_manager.cpp

    engine/src/assets/asset_manager.cpp
    engine/src/assets/asset_types.cpp
    engine/src/audio/audio_manager.cpp
)

target_include_directories(sao_engine
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/engine/include
)

target_compile_features(sao_engine PUBLIC cxx_std_17)

target_compile_definitions(sao_engine
    PRIVATE SDL_MAIN_HANDLED
)

target_link_libraries(sao_engine
    PUBLIC
        SDL2::SDL2-static
        SDL2_mixer::SDL2_mixer-static
    PRIVATE
        OpenGL::GL
        SDL2_image::SDL2_image-static
)

# Application
add_executable(sao1x
    app/src/main.cpp
)

target_link_libraries(sao1x PRIVATE sao_engine)

# Automated tests
if(BUILD_TESTING)
    add_executable(sao_tests
        tests/src/engine_tests.cpp
        tests/src/platform_tests.cpp
        tests/src/rendering_tests.cpp
        tests/src/input_tests.cpp
        tests/src/scene_tests.cpp
        tests/src/asset_tests.cpp
        tests/src/asset_fixtures.cpp
        tests/src/audio_tests.cpp
    )

    target_link_libraries(sao_tests PRIVATE sao_engine)
    target_link_libraries(sao_tests PRIVATE SDL2_image::SDL2_image-static)

    add_test(
        NAME Sao1X_Engine_Tests
        COMMAND sao_tests
    )
endif()
