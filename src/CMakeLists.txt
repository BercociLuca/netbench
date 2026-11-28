add_library(netbench_core)

target_sources(netbench_core
    PRIVATE
        stats.cpp
        socket.cpp
)

target_include_directories(netbench_core
    PUBLIC ${CMAKE_SOURCE_DIR}/include
)

if(MSVC)
    target_compile_options(netbench_core PRIVATE /W4)
else()
    target_compile_options(netbench_core PRIVATE -Wall -Wextra -Wpedantic)
endif()
