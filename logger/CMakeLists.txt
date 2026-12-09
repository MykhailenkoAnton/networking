set(PROJECT_NAME logger)

set(SOURCE_FILES
    log.h
    log.cpp
)

add_library(${PROJECT_NAME} ${SOURCE_FILES})
target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_SOURCE_DIR})