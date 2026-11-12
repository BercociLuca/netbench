add_executable(netbench_server server.cpp)
target_link_libraries(netbench_server PRIVATE netbench_core)

add_executable(netbench_client client.cpp)
target_link_libraries(netbench_client PRIVATE netbench_core)

if(MSVC)
    target_compile_options(netbench_server PRIVATE /W4)
    target_compile_options(netbench_client PRIVATE /W4)
else()
    target_compile_options(netbench_server PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(netbench_client PRIVATE -Wall -Wextra -Wpedantic)
endif()
