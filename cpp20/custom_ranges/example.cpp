#include "custom_ranges.hpp"
#include <cassert>
#include <iostream>
#include <vector>
#include <ranges>

int main() {
    std::vector<int> v{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

    // stride(v, 3) — каждый третий элемент
    std::vector<int> result;
    for (int x : custom::stride(v, 3)) {
        result.push_back(x);
    }
    assert((result == std::vector<int>{0, 3, 6, 9}));

    // Работает с views::take
    std::vector<int> taken;
    for (int x : custom::stride(v, 2) | std::views::take(3)) {
        taken.push_back(x);
    }
    assert((taken == std::vector<int>{0, 2, 4}));

    // Работает с views::filter
    std::vector<int> filtered;
    for (int x : custom::stride(v, 2) | std::views::filter([](int n) { return n > 4; })) {
        filtered.push_back(x);
    }
    assert((filtered == std::vector<int>{6, 8}));

    // size() для sized_range
    assert(custom::stride(v, 3).size() == 4);

    // CTAD через deduction guide
    custom::stride_view sv(v, 2);
    std::cout << "stride_view(v, 2): ";
    for (int x : sv) std::cout << x << ' ';
    std::cout << '\n';

    std::cout << "Custom Ranges: stride view works with | and views\n";
    return 0;
}
