#include <cassert>
#include <iostream>
#include <string>
#include "sfinae.hpp"

struct WithFoo {
    void foo() {}
};

struct WithoutFoo {};

int main() {
    // has_foo
    static_assert(has_foo<WithFoo>::value, "WithFoo has foo()");
    static_assert(!has_foo<WithoutFoo>::value, "WithoutFoo has no foo()");
    static_assert(!has_foo<int>::value, "int has no foo()");

    // enable_if: twice
    assert(twice(5) == 10);
    assert(twice(1.5) == 3.0);

    // is_null: две перегрузки
    int* p = nullptr;
    int x = 0;
    assert(is_null(p) == true);
    assert(is_null(x) == false);
    assert(is_null(42) == false);

    std::cout << "SFINAE example OK\n";
    return 0;
}