set(PROJECT_NAME networking)

set(SOURCE_FILES

    tcp_socket.cpp
    tcp_socket.h
    sock_addr.h
    types.h
    tlk.h
    tlk.cpp
    tcp_server.h
    tcp_server.cpp
    tcp_connection.h
    tcp_connection.cpp
    acceptor.h
    acceptor.cpp
    poller.h
    poller.cpp
    channel.h
    channel.cpp
    buffer.h
    buffer.cpp
    tcp_client.h
    tcp_client.cpp
    duration.h
    platforms/windows/wsapoller.h
    platforms/windows/wsapoller.cpp
    platforms/linux/poller.h
    platforms/linux/poller.cpp
    poller_factory.h
    Iplatform_poller.h
)


add_library(${PROJECT_NAME} ${SOURCE_FILES})
target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_SOURCE_DIR})

if(WIN32)
    target_link_libraries(${PROJECT_NAME} PRIVATE ws2_32)
endif()

target_link_libraries(${PROJECT_NAME} PRIVATE logger)