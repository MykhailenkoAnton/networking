set(GTEST_DIR ${CMAKE_SOURCE_DIR}/third_party/googletest/googletest)

add_executable (test_exec
buffer_test.cpp
logger_test.cpp
duration_test.cpp
${GTEST_DIR}/src/gtest-all.cc
${GTEST_DIR}/src/gtest_main.cc
)

target_include_directories(test_exec PRIVATE
${GTEST_DIR}/include
${GTEST_DIR}
)

target_link_libraries(test_exec PRIVATE networking)
target_link_libraries(test_exec PRIVATE logger)

# include (CTest)
add_test(NAME test_exec COMMAND test_exec)



