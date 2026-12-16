#pragma once
#include <format>
#include <string>
#include <cstdint>

// std::formatter (C++20): специализация для пользовательских типов.
// Позволяет использовать std::format и std::print с вашими типами,
// поддерживая format specifiers (выравнивание, ширина, точность).
//
// В отличие от operator<<, formatter:
// - не требует включать <ostream> в заголовок;
// - поддерживает format specifiers;
// - работает с std::print (C++23) и std::format_to.

// --- Тип 1: Point (две координаты) ---
struct Point {
    double x;
    double y;
};

// Специализация std::formatter для Point
template<>
struct std::formatter<Point> {
    // Парсим format spec: поддерживаем "{:.2f}" для точности
    constexpr auto parse(std::format_parse_context& ctx) {
        auto it = ctx.begin();
        auto end = ctx.end();

        // Если есть ':' — парсим precision
        if (it != end && *it == '.') {
            ++it;
            precision_ = 0;
            while (it != end && *it >= '0' && *it <= '9') {
                precision_ = precision_ * 10 + (*it - '0');
                ++it;
            }
        }

        // Пропускаем до '}' или конца
        while (it != end && *it != '}') ++it;
        return it;
    }

    // Форматируем Point
    auto format(const Point& p, std::format_context& ctx) const {
        if (precision_ >= 0) {
            return std::format_to(ctx.out(), "({:.{}f}, {:.{}f})",
                                  p.x, precision_, p.y, precision_);
        }
        return std::format_to(ctx.out(), "({}, {})", p.x, p.y);
    }

private:
    int precision_ = -1;
};

// --- Тип 2: Color (enum) ---
enum class Color { Red, Green, Blue };

template<>
struct std::formatter<Color> {
    constexpr auto parse(std::format_parse_context& ctx) {
        return ctx.begin();
    }

    auto format(Color c, std::format_context& ctx) const {
        switch (c) {
            case Color::Red:   return std::format_to(ctx.out(), "Red");
            case Color::Green: return std::format_to(ctx.out(), "Green");
            case Color::Blue:  return std::format_to(ctx.out(), "Blue");
        }
        return std::format_to(ctx.out(), "Unknown");
    }
};

// --- Тип 3: User (struct с несколькими полями) ---
struct User {
    std::string name;
    int age;
};

template<>
struct std::formatter<User> {
    constexpr auto parse(std::format_parse_context& ctx) {
        return ctx.begin();
    }

    auto format(const User& u, std::format_context& ctx) const {
        return std::format_to(ctx.out(), "User{{name={}, age={}}}",
                              u.name, u.age);
    }
};