set(PROJECT_NAME networking)

set(SOURCE_FILES

    tcp_socket.cpp
    tcp_socket.h
    sock_addr.h
    types.h
    tlk.h
    tlk.cpp
)

add_library(${PROJECT_NAME} ${SOURCE_FILES})
target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_SOURCE_DIR}/libs)
target_link_libraries(${PROJECT_NAME} PRIVATE ws2_32)