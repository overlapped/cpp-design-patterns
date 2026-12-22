#include <cassert>
#include <iostream>
#include "erase_remove.hpp"

int main() {
    std::vector<int> v{1, 2, 3, 2, 4, 2, 5};

    // Плохо: std::remove не удаляет, размер не меняется
    auto it = std::remove(v.begin(), v.end(), 2);
    assert(v.size() == 7);                      // размер прежний!
    assert(std::distance(v.begin(), it) == 4);  // «логический» размер
    // В хвосте — мусор: {1,3,4,5,?,?,?}

    // Хорошо: erase_value действительно удаляет
    v = {1, 2, 3, 2, 4, 2, 5};
    erase_value(v, 2);
    assert((v == std::vector<int>{1, 3, 4, 5}));

    // Erase-Remove-If для предиката
    v = {1, 2, 3, 4, 5, 6};
    erase_if(v, [](int x) { return x % 2 == 0; });
    assert((v == std::vector<int>{1, 3, 5}));

    std::cout << "Erase-Remove example OK\n";
    return 0;
}