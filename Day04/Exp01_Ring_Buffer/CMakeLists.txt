cmake_minimum_required(VERSION 3.22)
project(day04_ring_buffer LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_library(ring_buffer STATIC core/src/ring_buffer.c)
target_include_directories(ring_buffer PUBLIC core/include)

add_executable(host_test host_test/main.c)
target_link_libraries(host_test PRIVATE ring_buffer)

enable_testing()
add_test(NAME ring_buffer_first_push COMMAND host_test)
