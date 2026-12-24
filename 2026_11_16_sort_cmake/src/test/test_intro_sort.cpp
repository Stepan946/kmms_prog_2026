#include <gtest/gtest.h>
#include <climits>
#include <vector>

#include "check_array.hpp"
#include "sort.hpp"

TEST(intro_sort, reverse_order) {
    std::vector<int> actual = {18, 17, 16, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
    const std::vector<int> expected = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18};

    biv::intro_sort(actual.data(), static_cast<int>(actual.size()));

    check_array(expected, actual);
}

TEST(intro_sort, duplicates_and_limits) {
    std::vector<int> actual = {0, INT_MAX, -1, 4, INT_MIN, 4, 0};
    const std::vector<int> expected = {INT_MIN, -1, 0, 0, 4, 4, INT_MAX};

    biv::intro_sort(actual.data(), static_cast<int>(actual.size()));

    check_array(expected, actual);
}

TEST(intro_sort, already_sorted) {
    std::vector<int> actual = {-9, -5, -4, -2, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 12, 16, 20};
    const std::vector<int> expected = actual;

    biv::intro_sort(actual.data(), static_cast<int>(actual.size()));

    check_array(expected, actual);
}
