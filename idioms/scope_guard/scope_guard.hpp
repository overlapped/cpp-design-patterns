#pragma once
#include <utility>

// Scope Guard: выполняет действие при выходе из области видимости.
// Аналог defer/finally. Полезно, когда очистка — не просто освобождение
// ресурса (для этого хватит RAII), а произвольное действие:
// откат транзакции, сброс флага, восстановление состояния.
//
// Реализация: объект хранит callable и флаг «активен». Деструктор
// вызывает callable, если флаг не сброшен через dismiss().

template<typename F>
class ScopeGuard {
public:
    explicit ScopeGuard(F f) : f_(std::move(f)) {}

    ~ScopeGuard() {
        if (active_) f_();
    }

    // Отменить выполнение (например, если операция завершилась успешно)
    void dismiss() noexcept { active_ = false; }

    // Не копируем, но двигаем — чтобы можно было вернуть из фабрики
    ScopeGuard(const ScopeGuard&) = delete;
    ScopeGuard& operator=(const ScopeGuard&) = delete;

    ScopeGuard(ScopeGuard&& other) noexcept
        : f_(std::move(other.f_)), active_(other.active_) {
        other.active_ = false;
    }
    ScopeGuard& operator=(ScopeGuard&&) = delete;

private:
    F f_;
    bool active_ = true;
};

// Фабрика — чтобы не писать тип F руками (CTAD в C++17, но
// работает и в C++11 с шаблонной функцией)
template<typename F>
ScopeGuard<F> make_scope_guard(F f) {
    return ScopeGuard<F>(std::move(f));
}

// Макро-хелпер для «безымянного» guard в текущей области видимости.
// Двойной уровень вложенности нужен, чтобы __LINE__ развернулся.
#define SCOPE_GUARD_CONCAT2(a, b) a##b
#define SCOPE_GUARD_CONCAT(a, b) SCOPE_GUARD_CONCAT2(a, b)
#define SCOPE_GUARD(f) \
    auto SCOPE_GUARD_CONCAT(scope_guard_, __LINE__) = make_scope_guard(f)