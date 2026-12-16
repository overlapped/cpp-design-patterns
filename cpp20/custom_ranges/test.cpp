#include <gtest/gtest.h>
#include "custom_ranges.hpp"
#include <vector>
#include <ranges>
#include <concepts>

TEST(CustomRangesTest, StrideBasic) {
    std::vector<int> v{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    std::vector<int> result;
    for (int x : custom::stride(v, 3)) result.push_back(x);
    EXPECT_EQ(result, (std::vector<int>{0, 3, 6, 9}));
}

TEST(CustomRangesTest, StrideWithTake) {
    std::vector<int> v{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    std::vector<int> result;
    for (int x : custom::stride(v, 2) | std::views::take(3)) {
        result.push_back(x);
    }
    EXPECT_EQ(result, (std::vector<int>{0, 2, 4}));
}

TEST(CustomRangesTest, StrideWithFilter) {
    std::vector<int> v{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    std::vector<int> result;
    for (int x : custom::stride(v, 2) | std::views::filter([](int n) { return n > 4; })) {
        result.push_back(x);
    }
    EXPECT_EQ(result, (std::vector<int>{6, 8}));
}

TEST(CustomRangesTest, StrideSize) {
    std::vector<int> v{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    EXPECT_EQ(custom::stride(v, 3).size(), 4u);
    EXPECT_EQ(custom::stride(v, 2).size(), 5u);
    EXPECT_EQ(custom::stride(v, 1).size(), 10u);
}

TEST(CustomRangesTest, StrideEmpty) {
    std::vector<int> v;
    std::vector<int> result;
    for (int x : custom::stride(v, 3)) result.push_back(x);
    EXPECT_TRUE(result.empty());
}

TEST(CustomRangesTest, StrideIsLazy) {
    std::vector<int> v{0, 1, 2, 3, 4};
    auto view = custom::stride(v, 2);
    v[0] = 100;   // view не копирует данные
    std::vector<int> result;
    for (int x : view) result.push_back(x);
    EXPECT_EQ(result[0], 100);
}

TEST(CustomRangesTest, DeductionGuideWorks) {
    std::vector<int> v{0, 1, 2, 3, 4, 5};

    // CTAD: stride_view(v, 2) выводит stride_view<ref_view<vector<int>>>
    custom::stride_view sv(v, 2);

    std::vector<int> result;
    for (int x : sv) result.push_back(x);
    EXPECT_EQ(result, (std::vector<int>{0, 2, 4}));

    // Тип тот же, что у фабрики
    auto from_factory = custom::stride(v, 2);
    static_assert(std::same_as<decltype(sv), decltype(from_factory)>);
}