# deducing this (C++23) — эволюция CRTP

`deducing this` (C++23) — это эволюция CRTP: вместо шаблонного
базового класса `Base<Derived>` используется нешаблонный базовый
класс с методом, принимающим `this auto&&`. Компилятор сам выводит
тип `*this`, и вызов `base.method()` диспетчеризуется к методу
наследника. Это проще, чем CRTP: не нужно передавать `Derived` в
шаблон, не нужно `static_cast<Derived*>(this)`.

## Файлы

- `crtp.hpp` — `Base` с `void interface(this auto&& self)`,
  `Derived1` и `Derived2` с `implementation()`. Примеры
  диспетчеризации к разным наследникам.
- `test.cpp` — проверяет, что `Base` вызывает метод наследника,
  что разные наследники дают разное поведение и что
  `this auto&&` работает без шаблонного параметра.

## Ключевые идеи

1. **`this auto const& self` — выведение типа `*this`.**
   `void print(this auto const& self)` — компилятор выводит тип
   `self` из объекта, на котором вызван метод. Для `Name` это
   `const Name&`, для `Point` — `const Point&`. Не нужно
   `static_cast<Derived*>(this)`.

2. **Нешаблонный базовый класс.**
   В CRTP базовый класс — `template<typename Derived> class Base`.
   В deducing this — `class Base` без шаблона. Это проще:
   не нужно писать `class Derived : public Base<Derived>`, достаточно
   `class Derived : public Base`.

3. **`to_string()` не виртуальный, но вызывается правильно.**
   `Name::to_string()` и `Point::to_string()` — обычные методы,
   не `virtual`. `Printable::print()` вызывает `self.to_string()`,
   и компилятор выбирает правильный по типу `self`. Это
   статическая диспетчеризация без vtable.

4. **`describe()` возвращает строку в скобках.**
   `describe()` возвращает `"[" + self.to_string() + "]"`. Для
   `Name{"Alice"}` это `"[Alice]"`, для `Point{3,4}` —
   `"[(3, 4)]"`. Тест `DifferentDerivedTypes`.

5. **`NoTemplateParameter` — проверка через `static_assert`.**
   Тест проверяет `static_assert(std::is_base_of_v<Printable, Name>)`:
   `Name` наследует `Printable` — **не шаблон**. В CRTP было бы
   `Base<Name>`. Это главное отличие deducing this от CRTP.

## Ограничения

1. **`deducing this` требует C++23.**
   В C++20/17 аналог — CRTP (`template<typename Derived> class Base`).
   В этом репозитории `deducing this` лежит в `cpp23/`, а
   классический CRTP — в `cpp20/crtp/`, чтобы читатель видел
   разницу.

2. **Не заменяет виртуальные функции для runtime-полиморфизма.**
   `deducing this` — статический полиморфизм: тип известен на
   этапе компиляции. Если нужно менять поведение в runtime —
   виртуальные функции или `std::variant` + `std::visit`.

3. **GCC 14 поддерживает `deducing this`, Clang 18 — нет.**
   Clang 18 не поддерживает `this auto&&` (появился в Clang 19).
   Если сборка на Clang падает — используйте GCC или
   классический CRTP.

## См. также

- [CRTP](../../cpp20/crtp/README.md) — классический CRTP;
  `deducing this` — его эволюция.
- [Type Erasure](../../idioms/type_erasure/README.md) — динамический
  полиморфизм без наследования; контраст с статическим.
- [Policy-Based Design](../../cpp20/policy_based_design/README.md) —
  тоже статический полиморфизм, но через политики.
- [docs/notes.md](../../docs/notes.md) — заметки по `cpp23/`.
