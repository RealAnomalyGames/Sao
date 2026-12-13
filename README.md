# Sao-1X

**A proprietary 2D game engine by Neptune Corporation.**

Sao-1X is a 2D-focused game engine designed to provide
an accessible and flexible game development environment.

## Features

- 2D game development
- Native SXScript programming language
- Sao Visual node-based programming
- Custom game editor
- Windows 64-bit exports
- Browser exports

## Technology

- C++17
- CMake
- OpenGL (planned)
- SDL2 (planned)
- WebAssembly (planned)

## Building

Requirements:
- CMake 3.16 or newer
- C++17-compatible compiler

Configure:

    cmake -S . -B build

Build:

    cmake --build build --config Release

Run tests:

    ctest --test-dir build -C Release --output-on-failure

## License

Sao-1X is proprietary software.

All Rights Reserved.
Copyright Neptune Corporation.
