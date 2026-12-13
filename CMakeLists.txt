cmake_minimum_required(VERSION 3.16)

project(Sao1X
    VERSION 0.1.0
    DESCRIPTION "Sao-1X Game Engine"
    LANGUAGES CXX
)

# C++17 configuration
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Enable testing
include(CTest)

# Engine library
add_library(sao_engine STATIC
    engine/src/core/engine.cpp
)

target_include_directories(sao_engine
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/engine/include
)

target_compile_features(sao_engine PUBLIC cxx_std_17)

# Engine executable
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
    )

    target_link_libraries(sao_tests
        PRIVATE sao_engine
    )

    add_test(
        NAME Sao1X_Engine_Tests
        COMMAND sao_tests
    )
endif()
