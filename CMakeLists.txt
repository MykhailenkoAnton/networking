cmake_minimum_required(VERSION 3.30)
project(messenger)

set(CMAKE_CXX_STANDARD 23)
add_subdirectory(networking)

add_subdirectory(client)
add_subdirectory(server)

enable_testing()
add_subdirectory (tests)

