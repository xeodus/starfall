cmake_minimum_required(VERSION 3.20)
project(Lobbster VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(OpenGL REQUIRED)

add_executable(
    chess
    src/main.cpp
    src/board.cpp
    src/move.cpp
    src/attack.cpp
    src/eval.cpp
)

target_link_libraries(
    chess 
    PRIVATE 
    OpenGL::GL
    OpenGL::GLU
)
