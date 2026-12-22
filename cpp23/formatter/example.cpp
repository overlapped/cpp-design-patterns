#include <cassert>
#include <format>
#include <iostream>
#include <print>
#include "formatter.hpp"

int main() {
    // 1. Point: базовый формат
    Point p{1.5, 2.5};
    std::string s1 = std::format("{}", p);
    assert(s1 == "(1.5, 2.5)");

    // 2. Point: precision
    std::string s2 = std::format("{:.2f}", p);
    assert(s2 == "(1.50, 2.50)");

    // 3. Color
    std::string s3 = std::format("{}", Color::Green);
    assert(s3 == "Green");

    // 4. User
    User u{"Alice", 30};
    std::string s4 = std::format("{}", u);
    assert(s4 == "User{name=Alice, age=30}");

    // 5. std::print (C++23) — прямой вывод
    std::print("Point: {}, Color: {}, User: {}\n", p, Color::Blue, u);

    std::cout << "std::formatter: custom types in std::format\n";
    return 0;
}