#include "cow.hpp"
#include <cassert>
#include <iostream>

int main() {
    CowString a("hello");
    assert(!a.isShared());

    // Копирование дешёвое: данные разделены
    CowString b = a;
    assert(a.isShared());
    assert(b.isShared());
    assert(a.str() == "hello");
    assert(b.str() == "hello");

    // Read-only не detach'ит
    (void)a.size();
    (void)b[0];
    assert(a.isShared());

    // Запись detach'ит только b
    b.append(" world");
    assert(!a.isShared());
    assert(!b.isShared());
    assert(a.str() == "hello");
    assert(b.str() == "hello world");

    std::cout << "COW: copy is cheap, write detaches\n";
    return 0;
}