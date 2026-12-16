#include <gtest/gtest.h>
#include "formatter.hpp"
#include <format>

TEST(FormatterTest, PointBasic) {
    Point p{1.5, 2.5};
    EXPECT_EQ(std::format("{}", p), "(1.5, 2.5)");
}

TEST(FormatterTest, PointPrecision) {
    Point p{1.23456, 2.34567};
    EXPECT_EQ(std::format("{:.2f}", p), "(1.23, 2.35)");
    EXPECT_EQ(std::format("{:.0f}", p), "(1, 2)");
}

TEST(FormatterTest, Color) {
    EXPECT_EQ(std::format("{}", Color::Red), "Red");
    EXPECT_EQ(std::format("{}", Color::Green), "Green");
    EXPECT_EQ(std::format("{}", Color::Blue), "Blue");
}

TEST(FormatterTest, User) {
    User u{"Bob", 25};
    EXPECT_EQ(std::format("{}", u), "User{name=Bob, age=25}");
}

TEST(FormatterTest, MultipleArgs) {
    Point p{1.0, 2.0};
    User u{"Carol", 40};
    EXPECT_EQ(std::format("{} + {}", p, u),
              "(1, 2) + User{name=Carol, age=40}");
}

TEST(FormatterTest, FormatTo) {
    Point p{3.0, 4.0};
    std::string out;
    std::format_to(std::back_inserter(out), "{}", p);
    EXPECT_EQ(out, "(3, 4)");
}