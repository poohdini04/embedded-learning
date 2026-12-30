cmake_minimum_required(VERSION 3.22)
project(day04_message_pool LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_library(message_pool STATIC core/src/message_pool.c)
target_include_directories(message_pool PUBLIC core/include)

add_executable(host_test host_test/main.c)
target_link_libraries(host_test PRIVATE message_pool)

enable_testing()
add_test(NAME message_pool_first_acquire COMMAND host_test)
