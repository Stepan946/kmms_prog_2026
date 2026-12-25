set(SORTS
    bubble_sort_classic
    bubble_sort_no_swaped_opt
    bubble_sort_last_swap
    shaker_sort
    shaker_sort_last_swap
    odd_even_sort
    comb_sort
    selection_sort
    insertion_sort
    binary_insertion_sort
    shell_sort
    quick_sort
    merge_sort
    heap_sort
    intro_sort
    msd_sort
    lsd_sort
)

foreach(name IN LISTS SORTS)
    set(TEST_TARGET test_${name})
    add_executable(${TEST_TARGET} test_${name}.cpp)
    target_link_libraries(${TEST_TARGET} PRIVATE gtest_main ${SORT_LIB})
    add_test(NAME ${TEST_TARGET} COMMAND ${TEST_TARGET})
endforeach()
