add_library(sort SHARED sort.cpp)

target_include_directories(sort PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

set(SORT_LIB sort PARENT_SCOPE)

set_target_properties(sort PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)
