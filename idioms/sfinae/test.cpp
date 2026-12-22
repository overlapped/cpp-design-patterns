#include <gtest/gtest.h>
#include <string>
#include "sfinae.hpp"

struct WithFoo {
    void foo() {}
};
struct WithoutFoo {};

TEST(SfinaeTest, HasFooDetection) {
    EXPECT_TRUE(has_foo<WithFoo>::value);
    EXPECT_FALSE(has_foo<WithoutFoo>::value);
    EXPECT_FALSE(has_foo<int>::value);
    EXPECT_FALSE(has_foo<std::string>::value);
}

TEST(SfinaeTest, EnableIfSelectsIntegral) {
    EXPECT_EQ(twice(5), 10);
    EXPECT_EQ(twice(0), 0);
}

TEST(SfinaeTest, EnableIfSelectsFloating) {
    EXPECT_DOUBLE_EQ(twice(2.5), 5.0);
    EXPECT_DOUBLE_EQ(twice(0.0), 0.0);
}

TEST(SfinaeTest, IsNullForPointers) {
    int* p = nullptr;
    EXPECT_TRUE(is_null(p));
    int x = 0;
    EXPECT_FALSE(is_null(&x));
}

TEST(SfinaeTest, IsNullForNonPointers) {
    EXPECT_FALSE(is_null(42));
    EXPECT_FALSE(is_null(std::string("x")));
}