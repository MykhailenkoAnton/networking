cmake_minimum_required(VERSION 3.30)
project(messenger)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_subdirectory(logger)
add_subdirectory(networking)

add_subdirectory(examples/client)
add_subdirectory(examples/server)

enable_testing()
add_subdirectory (tests)

