#include <gtest/gtest.h>
#include <vector>

#include "check_array.hpp"
#include "sort.hpp"

TEST(bubble_sort_classic, without_equal_elements) {
    std::vector<int> actual = {1, 8, 2, 5, 3, 11};
    const std::vector<int> expected = {1, 2, 3, 5, 8, 11};

    biv::bubble_sort_classic(actual.data(), static_cast<int>(actual.size()));

    check_array(expected, actual);
}

TEST(bubble_sort_classic, already_sorted) {
    std::vector<int> actual = {1, 2, 3, 4, 5};
    const std::vector<int> expected = actual;

    biv::bubble_sort_classic(actual.data(), static_cast<int>(actual.size()));

    check_array(expected, actual);
}

TEST(bubble_sort_classic, duplicate_elements) {
    std::vector<int> actual = {5, 2, 5, 1, 2};
    const std::vector<int> expected = {1, 2, 2, 5, 5};

    biv::bubble_sort_classic(actual.data(), static_cast<int>(actual.size()));

    check_array(expected, actual);
}
