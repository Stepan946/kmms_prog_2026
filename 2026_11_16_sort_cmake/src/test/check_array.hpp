#pragma once

#include <gtest/gtest.h>
#include <vector>

inline void check_array(const std::vector<int>& expected, const std::vector<int>& actual) {
    ASSERT_EQ(expected.size(), actual.size()) << "Размеры массивов различаются";
    for (std::size_t i = 0; i < expected.size(); ++i) {
        ASSERT_EQ(expected[i], actual[i]) << "Ошибка в элементе с индексом " << i;
    }
}
