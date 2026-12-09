set(PROJECT_NAME client)

set(SOURCE
   client.cpp
)

add_executable(${PROJECT_NAME} ${SOURCE})

target_link_libraries(${PROJECT_NAME} PUBLIC networking)