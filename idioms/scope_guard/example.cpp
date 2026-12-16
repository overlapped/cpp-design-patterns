#include "scope_guard.hpp"
#include <cassert>
#include <iostream>

int main() {
    int flag = 0;
    {
        SCOPE_GUARD([&] { flag = 1; });
        assert(flag == 0);
    }
    assert(flag == 1);

    // dismiss(): отменяем выполнение
    int counter = 0;
    {
        auto g = make_scope_guard([&] { ++counter; });
        g.dismiss();
    }
    assert(counter == 0);

    // «Транзакция»: коммит при успехе, откат при исключении
    bool committed = false;
    bool rolled_back = false;
    try {
        auto tx = make_scope_guard([&] {
            if (!committed) rolled_back = true;
        });
        committed = true;
        tx.dismiss();
    } catch (...) {
        // сюда не попадём
    }
    assert(committed);
    assert(!rolled_back);

    std::cout << "Scope Guard example OK\n";
    return 0;
}