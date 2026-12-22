#include <gtest/gtest.h>
#include <vector>
#include "erase_remove.hpp"

TEST(EraseRemoveTest, RemoveValue) {
    std::vector<int> v{1, 2, 3, 2, 4};
    erase_value(v, 2);
    EXPECT_EQ(v, (std::vector<int>{1, 3, 4}));
}

TEST(EraseRemoveTest, RemoveIfPredicate) {
    std::vector<int> v{1, 2, 3, 4, 5, 6};
    erase_if(v, [](int x) { return x % 2 == 0; });
    EXPECT_EQ(v, (std::vector<int>{1, 3, 5}));
}

TEST(EraseRemoveTest, NothingToRemove) {
    std::vector<int> v{1, 2, 3};
    erase_value(v, 99);
    EXPECT_EQ(v, (std::vector<int>{1, 2, 3}));
}

TEST(EraseRemoveTest, RemoveAll) {
    std::vector<int> v{7, 7, 7};
    erase_value(v, 7);
    EXPECT_TRUE(v.empty());
}

TEST(EraseRemoveTest, RawRemoveDoesNotShrink) {
    // Демонстрация ловушки: std::remove сам по себе размер не меняет
    std::vector<int> v{1, 2, 3, 2};
    auto new_end = std::remove(v.begin(), v.end(), 2);
    EXPECT_EQ(v.size(), 4u);
    EXPECT_EQ(std::distance(v.begin(), new_end), 2);
}