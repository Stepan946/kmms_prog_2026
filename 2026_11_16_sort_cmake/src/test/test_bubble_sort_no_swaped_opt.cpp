#include <gtest/gtest.h>
#include <climits>
#include <vector>

#include "check_array.hpp"
#include "sort.hpp"

TEST(bubble_sort_no_swaped_opt, reverse_order) {
    std::vector<int> actual = {7, 5, 3, 1, 0, -2};
    const std::vector<int> expected = {-2, 0, 1, 3, 5, 7};

    biv::bubble_sort_no_swaped_opt(actual.data(), static_cast<int>(actual.size()));

    check_array(expected, actual);
}

TEST(bubble_sort_no_swaped_opt, duplicates_and_limits) {
    std::vector<int> actual = {0, INT_MAX, -1, 4, INT_MIN, 4, 0};
    const std::vector<int> expected = {INT_MIN, -1, 0, 0, 4, 4, INT_MAX};

    biv::bubble_sort_no_swaped_opt(actual.data(), static_cast<int>(actual.size()));

    check_array(expected, actual);
}

TEST(bubble_sort_no_swaped_opt, already_sorted) {
    std::vector<int> actual = {-9, -5, -4, -2, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 12, 16, 20};
    const std::vector<int> expected = actual;

    biv::bubble_sort_no_swaped_opt(actual.data(), static_cast<int>(actual.size()));

    check_array(expected, actual);
}
