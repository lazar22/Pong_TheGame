cmake_minimum_required(VERSION 4.0)
project(Pong)

set(CMAKE_CXX_STANDARD 26)

set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /SUBSYSTEM:WINDOWS")

add_executable(Pong WIN32 src/win32_platform.cpp
        lib/renderer/renderer.cpp
        lib/game/game.cpp
)

target_include_directories(Pong PRIVATE include lib/renderer lib/game)
