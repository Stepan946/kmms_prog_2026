#include "sort.hpp"

#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
#include <vector>

struct Algorithm {
    const char* name;
    void (*sort)(int*, int);
};

int main() {
    const Algorithm algorithms[] = {
        {"Классический пузырёк", biv::bubble_sort_classic},
        {"Пузырёк с ранним выходом", biv::bubble_sort_no_swaped_opt},
        {"Пузырёк с границей по последнему обмену", biv::bubble_sort_last_swap},
        {"Шейкерная", biv::shaker_sort},
        {"Шейкерная с оптимизацией правой границы", biv::shaker_sort_last_swap},
        {"Чётно-нечётная", biv::odd_even_sort},
        {"Расчёской", biv::comb_sort},
        {"Выбором", biv::selection_sort},
        {"Вставками", biv::insertion_sort},
        {"Вставками с бинарным поиском", biv::binary_insertion_sort},
        {"Шелла", biv::shell_sort},
        {"Быстрая с медианой трёх", biv::quick_sort},
        {"Слиянием", biv::merge_sort},
        {"Пирамидальная", biv::heap_sort},
        {"Introsort", biv::intro_sort},
        {"MSD", biv::msd_sort},
        {"LSD", biv::lsd_sort},
    };

    std::mt19937 generator(2026);
    std::uniform_int_distribution<int> random_value(-1000000, 1000000);
    std::vector<int> inputs[] = {std::vector<int>(10000), std::vector<int>(100000)};
    for (auto& input : inputs) {
        for (int& value : input) value = random_value(generator);
    }

    std::cout << "| Сортировка | 10 000, мс | 100 000, мс |\n"
              << "|:---|---:|---:|\n" << std::fixed << std::setprecision(3);
    for (const auto& algorithm : algorithms) {
        std::cout << "| " << algorithm.name << " |";
        for (const auto& input : inputs) {
            auto data = input;
            auto start = std::chrono::steady_clock::now();
            algorithm.sort(data.data(), static_cast<int>(data.size()));
            auto end = std::chrono::steady_clock::now();
            std::chrono::duration<double, std::milli> elapsed = end - start;

            auto expected = input;
            std::sort(expected.begin(), expected.end());
            if (data != expected) {
                std::cerr << "Ошибка сортировки: " << algorithm.name << '\n';
                return 1;
            }
            std::cout << ' ' << elapsed.count() << " |";
        }
        std::cout << std::endl;
    }
}
