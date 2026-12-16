#include <gtest/gtest.h>
#include "cow.hpp"

TEST(CowTest, CopyIsShared) {
    CowString a("abc");
    CowString b = a;
    EXPECT_TRUE(a.isShared());
    EXPECT_TRUE(b.isShared());
    EXPECT_EQ(a.str(), "abc");
    EXPECT_EQ(b.str(), "abc");
}

TEST(CowTest, ReadDoesNotDetach) {
    CowString a("abc");
    CowString b = a;
    (void)a.size();
    (void)b[0];
    EXPECT_TRUE(a.isShared());
    EXPECT_TRUE(b.isShared());
}

TEST(CowTest, WriteDetaches) {
    CowString a("abc");
    CowString b = a;
    b.append("def");
    EXPECT_FALSE(a.isShared());
    EXPECT_FALSE(b.isShared());
    EXPECT_EQ(a.str(), "abc");
    EXPECT_EQ(b.str(), "abcdef");
}

TEST(CowTest, SetDetaches) {
    CowString a("abc");
    CowString b = a;
    b.set(0, 'X');
    EXPECT_EQ(a.str(), "abc");
    EXPECT_EQ(b.str(), "Xbc");
}

TEST(CowTest, MoveTransfersOwnership) {
    CowString a("abc");
    CowString b = std::move(a);
    EXPECT_FALSE(b.isShared());
    EXPECT_EQ(b.str(), "abc");
}