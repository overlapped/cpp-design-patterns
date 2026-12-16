# Prototype (C++20, `std::make_unique` и концепт `Cloneable`)

Prototype в C++20 — тот же паттерн, но с двумя улучшениями:
`clone()` использует `std::make_unique` вместо
`std::unique_ptr<Shape>(new ...)`, а корректность реализации
проверяется концептом `Cloneable` через `static_assert`. Концепт
требует, чтобы `t.clone()` возвращал `std::unique_ptr<Shape>` —
это ловит ошибки на этапе компиляции.

## Файлы

- `prototype.hpp` — `Shape` (абстрактный с `clone() const` и
  `name() const`), `Circle`/`Square` (реализации с
  `std::make_unique`), концепт `Cloneable` и `static_assert` для
  обоих классов.
- `example.cpp` — создаёт `Square(4)`, клонирует, проверяет через
  `dynamic_cast`, что сторона копии равна 4.
- `test.cpp` — GoogleTest: `CloneKeepsData` (копия сохраняет
  радиус 11) и `CloneIsIndependent` (изменение копии не меняет
  оригинал).

## Ключевые идеи

1. **`clone()` — виртуальный копирующий конструктор.**
   `virtual std::unique_ptr<Shape> clone() const = 0` — контракт.
   Каждый класс реализует его через `std::make_unique<Circle>(*this)`
   или `std::make_unique<Square>(*this)`.

2. **`std::make_unique` вместо `new`.**
   `std::make_unique<Circle>(*this)` — безопаснее и короче, чем
   `std::unique_ptr<Shape>(new Circle(*this))`. Исключение при
   создании не приводит к утечке. Это единственное синтаксическое
   отличие от `cpp11/prototype/`.

3. **Концепт `Cloneable`.**
   `template<typename T> concept Cloneable = requires(const T& t) {
   { t.clone() } -> std::same_as<std::unique_ptr<Shape>>; };` —
   проверяет, что тип имеет `clone()`, возвращающий
   `unique_ptr<Shape>`. `static_assert(Cloneable<Circle>)` и
   `static_assert(Cloneable<Square>)` ловят ошибки на этапе
   компиляции: если `clone()` вернёт не тот тип или будет не
   `const`, сборка упадёт.

4. **`dynamic_cast` для доступа к полям.**
   `clone()` возвращает `unique_ptr<Shape>`, поэтому для доступа к
   `radius`/`side` используется `dynamic_cast<Circle*>`/
   `dynamic_cast<Square*>`. Это цена полиморфного клонирования.

5. **Prototype vs Factory.**
   Factory создаёт объект по параметрам; Prototype копирует
   существующий. Prototype полезен, когда создание с нуля дорого
   или когда конкретный тип неизвестен.

## Ограничения

1. **Prototype требует `clone()` в каждом классе.**
   Каждый наследник `Shape` должен реализовать `clone()`. Концепт
   `Cloneable` проверяет корректность, но не убирает boilerplate:
   для каждого нового типа — свой `clone()`.

2. **Prototype и `dynamic_cast`.**
   Клиент вынужден использовать `dynamic_cast`, чтобы получить
   доступ к полям конкретного типа. Это медленнее и менее безопасно,
   чем шаблоны. Альтернатива — шаблонный `clone<T>()` или
   посетитель (Visitor).

3. **Prototype и срезывание (slicing).**
   Если `clone()` реализован как
   `return std::make_unique<Shape>(*this)`, произойдёт срезывание:
   копия будет базовым `Shape`, а не `Circle`. Поэтому `clone()`
   должен быть виртуальным и переопределён в каждом классе.

4. **Prototype и владение.**
   `unique_ptr<Shape>` — клиент владеет копией. Если копия нужна
   нескольким владельцам, используйте `shared_ptr`. В примере —
   единственный владелец.

5. **Prototype и производительность.**
   `std::make_unique<Circle>(*this)` — аллокация в куче. Для
   частого клонирования это может быть дорого. Альтернатива — пул
   объектов или `std::pmr`. В примере — единичные клоны.

## См. также

- [Prototype (C++11)](../../../cpp11/prototype/README.md) — тот же
  паттерн через `std::unique_ptr<Shape>(new ...)`: семантика та же,
  синтаксис длиннее, концепта нет.
- [Factory Method (C++20)](../../../cpp20/factory_method/README.md) —
  создаёт объекты по параметрам; Prototype копирует существующие.
- [Builder (C++20)](../../../cpp20/builder/README.md) — пошаговое
  создание сложного объекта; Prototype — копирование готового.
- [docs/notes.md](../../../docs/notes.md) — заметки по `cpp20/`.