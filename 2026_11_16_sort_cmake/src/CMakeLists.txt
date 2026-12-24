cmake_minimum_required(VERSION 3.16)

project(SortingProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(WIN32)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
endif()
if(MSVC)
    add_compile_options(/utf-8)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
endif()

add_subdirectory(sort)
add_executable(benchmark benchmark.cpp)
target_link_libraries(benchmark PRIVATE ${SORT_LIB})

enable_testing()
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
add_subdirectory(../lib/googletest googletest_build)
add_subdirectory(test)
