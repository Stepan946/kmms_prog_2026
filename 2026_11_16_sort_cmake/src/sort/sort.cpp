#include "sort.hpp"

#include <algorithm>
#include <limits>
#include <vector>

void biv::bubble_sort_classic(int* arr, const int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void biv::bubble_sort_no_swaped_opt(int* arr, const int size) {
    for (int right = size - 1; right > 0; --right) {
        bool swapped = false;
        for (int j = 0; j < right; ++j) {
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

namespace {
    int forward_pass(int* arr, int left, int right) {
        int last = left;
        for (int j = left; j < right; ++j) {
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
                last = j;
            }
        }
        return last;
    }

    void shaker(int* arr, int size, bool use_last_swap) {
        int left = 0;
        int right = size - 1;
        while (left < right) {
            int last = forward_pass(arr, left, right);
            if (use_last_swap) {
                right = last;
            } else {
                --right;
            }
            bool swapped = false;
            for (int j = right; j > left; --j) {
                if (arr[j - 1] > arr[j]) {
                    std::swap(arr[j - 1], arr[j]);
                    swapped = true;
                }
            }
            if (!swapped) break;
            ++left;
        }
    }
}

void biv::bubble_sort_last_swap(int* arr, const int size) {
    int right = size - 1;
    while (right > 0) {
        right = forward_pass(arr, 0, right);
    }
}

void biv::shaker_sort(int* arr, const int size) {
    shaker(arr, size, false);
}

void biv::shaker_sort_last_swap(int* arr, const int size) {
    shaker(arr, size, true);
}

void biv::odd_even_sort(int* arr, const int size) {
    bool swapped;
    do {
        swapped = false;
        for (int start = 0; start < 2; ++start) {
            for (int i = start; i < size - 1; i += 2) {
                if (arr[i] > arr[i + 1]) {
                    std::swap(arr[i], arr[i + 1]);
                    swapped = true;
                }
            }
        }
    } while (swapped);
}

void biv::comb_sort(int* arr, const int size) {
    int gap = size;
    bool swapped = true;
    while (gap > 1 || swapped) {
        gap = std::max(1, int(gap / 1.3));
        swapped = false;
        for (int i = 0; i < size - gap; ++i) {
            if (arr[i] > arr[i + gap]) {
                std::swap(arr[i], arr[i + gap]);
                swapped = true;
            }
        }
    }
}

void biv::selection_sort(int* arr, const int size) {
    for (int i = 0; i < size - 1; ++i) {
        int smallest = i;
        for (int j = i + 1; j < size; ++j) {
            if (arr[j] < arr[smallest]) smallest = j;
        }
        std::swap(arr[i], arr[smallest]);
    }
}

void biv::insertion_sort(int* arr, const int size) {
    for (int i = 1; i < size; ++i) {
        int value = arr[i];
        int j = i;
        while (j > 0 && arr[j - 1] > value) {
            arr[j] = arr[j - 1];
            --j;
        }
        arr[j] = value;
    }
}

void biv::binary_insertion_sort(int* arr, const int size) {
    for (int i = 1; i < size; ++i) {
        int value = arr[i];
        int left = 0, right = i;
        while (left < right) {
            int mid = left + (right - left) / 2;
            if (arr[mid] <= value) left = mid + 1;
            else right = mid;
        }
        for (int j = i; j > left; --j) arr[j] = arr[j - 1];
        arr[left] = value;
    }
}

void biv::shell_sort(int* arr, const int size) {
    for (int gap = size / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < size; ++i) {
            int value = arr[i];
            int j = i;
            while (j >= gap && arr[j - gap] > value) {
                arr[j] = arr[j - gap];
                j -= gap;
            }
            arr[j] = value;
        }
    }
}

namespace {
    void sift_down(int* arr, int root, int size) {
        while (root < size / 2) {
            int child = 2 * root + 1;
            if (child + 1 < size && arr[child + 1] > arr[child]) ++child;
            if (arr[root] >= arr[child]) break;
            std::swap(arr[root], arr[child]);
            root = child;
        }
    }

    void merge_parts(int* arr, int size, int* buffer) {
        if (size < 2) return;
        int mid = size / 2;
        merge_parts(arr, mid, buffer);
        merge_parts(arr + mid, size - mid, buffer);
        int left = 0;
        int right = mid;
        int k = 0;
        while (left < mid && right < size) {
            if (arr[left] <= arr[right]) {
                buffer[k++] = arr[left++];
            } else {
                buffer[k++] = arr[right++];
            }
        }
        while (left < mid) buffer[k++] = arr[left++];
        while (right < size) buffer[k++] = arr[right++];
        std::copy_n(buffer, size, arr);
    }

    int median(int a, int b, int c) {
        if (a > b) std::swap(a, b);
        if (b > c) std::swap(b, c);
        if (a > b) std::swap(a, b);
        return b;
    }

    // Отрицательная глубина означает обычную быструю сортировку.
    void quick(int* arr, int size, int depth) {
        while (size > 1) {
            if (depth >= 0) {
                if (size <= 16) {
                    biv::insertion_sort(arr, size);
                    return;
                }
                if (depth == 0) {
                    biv::heap_sort(arr, size);
                    return;
                }
                --depth;
            }
            int pivot = median(arr[0], arr[size / 2], arr[size - 1]);
            int i = 0, j = size - 1;
            while (i <= j) {
                while (arr[i] < pivot) ++i;
                while (arr[j] > pivot) --j;
                if (i <= j) {
                    std::swap(arr[i], arr[j]);
                    ++i;
                    --j;
                }
            }
            // Рекурсия только для меньшей части ограничивает расход стека.
            if (j + 1 < size - i) {
                quick(arr, j + 1, depth);
                arr += i;
                size -= i;
            } else {
                quick(arr + i, size - i, depth);
                size = j + 1;
            }
        }
    }
}

void biv::quick_sort(int* arr, const int size) {
    quick(arr, size, -1);
}

void biv::intro_sort(int* arr, const int size) {
    int depth = 0;
    for (int n = size; n > 1; n /= 2) depth += 2;
    quick(arr, size, depth);
}

void biv::merge_sort(int* arr, const int size) {
    if (size < 2) return;
    std::vector<int> buffer(size);
    merge_parts(arr, size, buffer.data());
}

void biv::heap_sort(int* arr, const int size) {
    for (int i = size / 2 - 1; i >= 0; --i) sift_down(arr, i, size);
    for (int end = size - 1; end > 0; --end) {
        std::swap(arr[0], arr[end]);
        sift_down(arr, 0, end);
    }
}

namespace {
    constexpr unsigned sign_bit = 1u << std::numeric_limits<int>::digits;

    unsigned key(int value) {
        // После инверсии знакового бита отрицательные числа идут первыми.
        return static_cast<unsigned>(value) ^ sign_bit;
    }

    void msd(int* arr, int size, unsigned mask) {
        if (size < 2 || mask == 0) return;
        int split = 0;
        for (int i = 0; i < size; ++i) {
            if ((key(arr[i]) & mask) == 0) {
                std::swap(arr[i], arr[split]);
                ++split;
            }
        }
        msd(arr, split, mask >> 1);
        msd(arr + split, size - split, mask >> 1);
    }
}

void biv::msd_sort(int* arr, const int size) {
    msd(arr, size, sign_bit);
}

void biv::lsd_sort(int* arr, const int size) {
    if (size < 2) return;
    std::vector<int> buffer(size);
    for (unsigned mask = 1; mask != 0; mask <<= 1) {
        int zeros = 0;
        for (int i = 0; i < size; ++i) {
            if ((key(arr[i]) & mask) == 0) ++zeros;
        }
        // Сначала пишем числа с нулевым битом, затем с единичным.
        int next_zero = 0;
        int next_one = zeros;
        for (int i = 0; i < size; ++i) {
            if ((key(arr[i]) & mask) == 0) {
                buffer[next_zero++] = arr[i];
            } else {
                buffer[next_one++] = arr[i];
            }
        }
        std::copy_n(buffer.data(), size, arr);
    }
}
