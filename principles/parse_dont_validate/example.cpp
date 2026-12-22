#include <cassert>
#include <iostream>
#include "parse_dont_validate.hpp"

int main() {
    // ❌ Плохо: валидация в каждом месте
    bad::sendEmail("alice@example.com");  // ок
    bool threw = false;
    try {
        bad::sendEmail("");
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    assert(threw);

    // ✅ Хорошо: парсинг на границе, внутри — без проверок
    auto email = good::Email::parse("alice@example.com");
    good::sendEmail(email);  // проверка не нужна — email уже валиден
    good::logEmail(email);

    // Ошибка парсинга — на границе, а не внутри логики
    threw = false;
    try {
        good::Email::parse("no-at-sign");
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    assert(threw);

    // NonEmptyString
    auto name = good::NonEmptyString::parse("Alice");
    assert(name.size() == 5);
    assert(name.value() == "Alice");

    threw = false;
    try {
        good::NonEmptyString::parse("");
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    assert(threw);

    std::cout << "Parse, Don't Validate: strict types at the boundary\n";
    return 0;
}