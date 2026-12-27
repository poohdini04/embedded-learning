add_executable(host_test main.c)
target_link_libraries(host_test PRIVATE core)
set_target_properties(host_test PROPERTIES C_EXTENSIONS OFF)

add_test(NAME clamp_boundaries COMMAND host_test)
