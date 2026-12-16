#pragma once
#include <string>
#include <string_view>
#include <stdexcept>
#include <cctype>

// Parse, Don't Validate: преобразуйте сырые данные в строгие типы
// на границе системы, чтобы внутри логики не проверять их повторно.
//
// «Плохо»: функция принимает std::string и в каждом месте проверяет
// «а не пустая ли она?». «Хорошо»: тип NonEmptyString гарантирует
// непустоту на уровне типа — внутри логики проверка не нужна.

// ❌ Плохо: валидация в каждом месте, где используется строка
namespace bad {
    // Принимает любую строку и проверяет её при каждом использовании
    inline void sendEmail(const std::string& email) {
        if (email.empty()) {
            throw std::invalid_argument("email is empty");
        }
        if (email.find('@') == std::string::npos) {
            throw std::invalid_argument("email has no @");
        }
        // ... отправка
    }

    inline void logEmail(const std::string& email) {
        // Снова проверяем — хотя вызывающий уже проверил
        if (email.empty()) {
            throw std::invalid_argument("email is empty");
        }
        // ... логирование
    }
}

// ✅ Хорошо: строгий тип на границе, внутри — без проверок
namespace good {
    // NonEmptyString гарантирует непустоту на уровне типа.
    // Создать его можно только через parse() — конструктор приватный.
    class NonEmptyString {
    public:
        // Парсинг: единственный способ создать NonEmptyString
        static NonEmptyString parse(std::string_view input) {
            if (input.empty()) {
                throw std::invalid_argument("string must not be empty");
            }
            return NonEmptyString(std::string(input));
        }

        const std::string& value() const { return value_; }
        std::size_t size() const { return value_.size(); }
        bool empty() const = delete;   // пустым быть не может

    private:
        explicit NonEmptyString(std::string s) : value_(std::move(s)) {}
        std::string value_;
    };

    // Email гарантирует наличие '@' на уровне типа.
    class Email {
    public:
        static Email parse(std::string_view input) {
            if (input.empty()) {
                throw std::invalid_argument("email must not be empty");
            }
            if (input.find('@') == std::string_view::npos) {
                throw std::invalid_argument("email must contain @");
            }
            return Email(std::string(input));
        }

        const std::string& value() const { return value_; }

    private:
        explicit Email(std::string s) : value_(std::move(s)) {}
        std::string value_;
    };

    // Внутри логики — без проверок: тип гарантирует инвариант
    inline void sendEmail(const Email& email) {
        // email.value() гарантированно содержит '@'
        // ... отправка
        (void)email;
    }

    inline void logEmail(const Email& email) {
        // Проверка не нужна — Email уже валиден
        (void)email;
    }
}