#include <gtest/gtest.h>
#include <stdexcept>
#include "scope_guard.hpp"

TEST(ScopeGuardTest, RunsOnScopeExit) {
    int n = 0;
    {
        auto g = make_scope_guard([&] { ++n; });
        EXPECT_EQ(n, 0);
    }
    EXPECT_EQ(n, 1);
}

TEST(ScopeGuardTest, RunsOnException) {
    int n = 0;
    try {
        auto g = make_scope_guard([&] { ++n; });
        throw std::runtime_error("boom");
    } catch (...) {
    }
    EXPECT_EQ(n, 1);
}

TEST(ScopeGuardTest, DismissPreventsRun) {
    int n = 0;
    {
        auto g = make_scope_guard([&] { ++n; });
        g.dismiss();
    }
    EXPECT_EQ(n, 0);
}

TEST(ScopeGuardTest, MoveTransfersResponsibility) {
    int n = 0;
    {
        auto g1 = make_scope_guard([&] { ++n; });
        auto g2 = std::move(g1);  // g1 больше не активен
    }
    EXPECT_EQ(n, 1);  // сработал только g2
}

TEST(ScopeGuardTest, MacroCreatesGuard) {
    int n = 0;
    {
        SCOPE_GUARD([&] { ++n; });
    }
    EXPECT_EQ(n, 1);
}

TEST(ScopeGuardTest, MultipleGuardsRunInReverseOrder) {
    std::vector<int> order;
    {
        SCOPE_GUARD([&] { order.push_back(1); });
        SCOPE_GUARD([&] { order.push_back(2); });
        SCOPE_GUARD([&] { order.push_back(3); });
    }
    EXPECT_EQ(order, (std::vector<int>{3, 2, 1}));
}