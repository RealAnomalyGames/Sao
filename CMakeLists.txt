cmake_minimum_required(VERSION 3.16)

project(Sao1X
    VERSION 0.2.0
    DESCRIPTION "Sao-1X Game Engine"
    LANGUAGES CXX
)

# C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)
include(FetchContent)

# SDL2 configuration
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

# Sao-1X engine library
add_library(sao_engine STATIC
    engine/src/core/engine.cpp
    engine/src/platform/window.cpp
    engine/src/platform/application.cpp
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
    PRIVATE SDL2::SDL2-static
)

# Sao-1X application
add_executable(sao1x
    app/src/main.cpp
)

target_link_libraries(sao1x
    PRIVATE sao_engine
)

# Automated tests
if(BUILD_TESTING)
    add_executable(sao_tests
        tests/src/engine_tests.cpp
        tests/src/platform_tests.cpp
    )

    target_link_libraries(sao_tests
        PRIVATE sao_engine
    )

    add_test(
        NAME Sao1X_Engine_Tests
        COMMAND sao_tests
    )
endif()
