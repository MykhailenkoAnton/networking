set(PROJECT_NAME server)

set(SOURCE
   server.cpp
)



add_executable(${PROJECT_NAME} ${SOURCE})

target_link_libraries(${PROJECT_NAME} PUBLIC networking)