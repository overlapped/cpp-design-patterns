# CRTP (C++11, статический полиморфизм)

CRTP (Curiously Recurring Template Pattern) — идиома C++: базовый
класс `Base<Derived>` вызывает методы `Derived` через
`static_cast<Derived*>(this)` без виртуальных функций. В примере
`Base<Derived>::interface()` вызывает `Derived::implementation()`.
`Counter : Base<Counter>` реализует `implementation()` и
`interface()` вызывает его. Это статический полиморфизм: вызов
разрешается на этапе компиляции, без vtable и без накладных
расходов на виртуальный вызов. В C++11 и C++20 версиях пример
**идентичен**: CRTP не использует ничего специфичного для
стандарта.

## Файлы

- `crtp.hpp` — `Base<Derived>` с `interface()`, который вызывает
  `static_cast<Derived*>(this)->implementation()`; `Derived :
  Base<Derived>` с `implementation()`.
- `example.cpp` — `Counter : Base<Counter>`, `c.interface()` дважды,
  проверяет `c.count == 2` (C++11) / `== 1` (C++20).
- `test.cpp` — GoogleTest: `CallsDerivedImpl` (C++11) /
  `StillWorks` (C++20) — `c.interface()`, `EXPECT_EQ(c.count, 1)`.

## Ключевые идеи

1. **`Base<Derived>` — шаблон, параметризованный наследником.**
   `template<typename Derived> class Base` — базовый класс знает
   своего наследника через параметр шаблона. `Derived` наследует
   `Base<Derived>` — это «курьёзно повторяющееся» наследование:
   класс наследует шаблон, параметризованный самим собой.

2. **`static_cast<Derived*>(this)` — статический полиморфизм.**
   `interface()` приводит `this` к `Derived*` и вызывает
   `implementation()`. Приведение статическое — компилятор знает
   тип `Derived`, vtable не нужен. Вызов разрешается на этапе
   компиляции, как обычный вызов функции.

3. **Нет виртуальных функций.**
   `interface()` и `implementation()` — не виртуальные. Нет
   vtable, нет накладных расходов на динамическую диспетчеризацию.
   Вызов `c.interface()` инлайнится, если компилятор видит
   определение. Это главное преимущество CRTP перед классическим
   полиморфизмом.

4. **`implementation()` должен быть в `Derived`.**
   `static_cast<Derived*>(this)->implementation()` требует, чтобы
   `Derived` имел метод `implementation()`. Если его нет —
   ошибка компиляции. Это статическая проверка: контракт
   проверяется компилятором, а не в runtime.

5. **CRTP vs виртуальные функции.**
   Виртуальные функции — динамический полиморфизм: тип известен в
   runtime, вызов через vtable. CRTP — статический полиморфизм: тип
   известен в compile time, вызов прямой. CRTP быстрее, но не
   поддерживает полиморфизм в runtime (нельзя хранить
   `Base<Derived>*` и вызывать `implementation()` для разных
   `Derived`).

## Ограничения

1. **CRTP и runtime-полиморфизм.**
   `Base<Derived>` — не общий базовый класс для разных `Derived`.
   Нельзя создать `std::vector<Base<Derived>*>` и вызывать
   `implementation()` для разных типов. Для runtime-полиморфизма
   нужны виртуальные функции или `std::variant`/`std::any`.

2. **CRTP и код-бloat.**
   Каждый `Derived` инстанцирует свой `Base<Derived>` — отдельный
   класс. Для большого числа `Derived` это увеличивает размер
   бинарника. Виртуальные функции используют одну vtable на класс,
   CRTP — отдельный `Base<Derived>` на каждый `Derived`.

3. **CRTP и `static_cast` — ответственность программиста.**
   `static_cast<Derived*>(this)` корректен, только если `this`
   действительно указывает на `Derived`. Если `Base<Derived>`
   наследуется неправильно (например, `class X : Base<Y>`), —
   undefined behavior. Компилятор не проверяет корректность
   `Derived` в `Base<Derived>`.

4. **CRTP и `implementation()` — не виртуальный.**
   `implementation()` в `Derived` не виртуальный. Если `Derived`
   наследует другой `Derived2`, который тоже наследует
   `Base<Derived2>`, — путаница. CRTP не поддерживает иерархию
   наследования так, как виртуальные функции.

5. **CRTP и `const`.**
   `interface()` не `const`, потому что вызывает
   `implementation()`, который может менять состояние. Если
   `implementation()` — `const`, `interface()` тоже можно сделать
   `const`. В примере `implementation()` меняет `count`, поэтому
   `interface()` не `const`.

## Где это нужно в реальной жизни

1. **Статический полиморфизм в библиотеках.**
   Библиотеки (Eigen, Boost) используют CRTP для статического
   полиморфизма: `Eigen::MatrixBase<Derived>` вызывает методы
   `Derived` без виртуальных функций. Это позволяет инлайнить
   вызовы и оптимизировать численные вычисления.

2. **Mixin-классы и примеси.**
   CRTP — основа mixin'ов: `template<typename Derived> class
   Comparable` добавляет `operator<`, `operator>`, `operator<=` и
   т. д. через `Derived::compare()`. `class MyInt : Comparable<MyInt>`
   получает все операторы сравнения бесплатно.

3. **Счётчики и метрики.**
   `template<typename Derived> class Counted` — CRTP-база, которая
   считает число созданных экземпляров `Derived`. `class Foo :
   Counted<Foo>` получает счётчик без дублирования кода. Это
   классический пример CRTP.

4. **Политики и стратегии.**
   `template<typename Derived, typename Policy> class Base` — CRTP
   с политиками. `Derived` выбирает политику (например,
   `ThreadSafePolicy`, `LockFreePolicy`), `Base` вызывает методы
   политики. Это static polymorphism без виртуальных функций.

5. **Сериализация и Visitor.**
   CRTP используется в Visitor: `template<typename Derived> class
   Visitor` с `visit(Derived&)` для каждого типа. `Derived` —
   конкретный visitor. Это позволяет обойтись без двойной
   диспетчеризации.

6. **Игровые движки и компоненты.**
   В ECS (Entity Component System) CRTP используется для
   компонентов: `template<typename Derived> class Component` —
   база, которая регистрирует `Derived` в системе. `Derived` не
   платит за виртуальные вызовы.

7. **Тестирование и моки.**
   CRTP позволяет подменить `implementation()` в тестах: `class
   MockCounter : Base<MockCounter>` с `implementation()`, который
   считает вызовы. Клиент работает с `Base<MockCounter>`, не зная
   о моке. Это static mock без виртуальных функций.

## См. также

- [CRTP (C++20)](../../../cpp20/crtp/README.md) — идентичная
  версия; CRTP не использует C++20-возможностей.
- [Template Method (C++11)](../../../cpp11/template_method/README.md) —
  фиксирует скелет алгоритма; CRTP — статический полиморфизм.
- [Strategy (C++11)](../../../cpp11/strategy/README.md) — runtime
  полиморфизм через `unique_ptr`; CRTP — compile-time.
- [Visitor (C++11)](../../../cpp11/visitor/README.md) — двойная
  диспетчеризация; CRTP упрощает Visitor.
- [docs/notes.md](../../../docs/notes.md) — заметки по `cpp11/` и
  `cpp20/`.