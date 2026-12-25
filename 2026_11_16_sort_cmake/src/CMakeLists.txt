add_subdirectory(sort)
add_subdirectory(test)

add_executable(${BENCHMARK_TARGET} benchmark.cpp)
target_link_libraries(${BENCHMARK_TARGET} PRIVATE ${SORT_LIB})
