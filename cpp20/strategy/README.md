# Strategy (C++20, std::function)

Strategy в C++20 можно реализовать через `std::function` вместо
интерфейса с виртуальным методом. `Sorter` хранит
`std::function<void(std::vector<int>&)>` и вызывает его в `sort()`.
Стратегия — любая callable с нужной сигнатурой: функция, лямбда,
функтор. Без интерфейса, без наследников, без `unique_ptr`.

## Файлы

- `strategy.hpp` — `Sorter` с `using SortFn =
  std::function<void(std::vector<int>&)>`, `setStrategy(SortFn)` и
  `sort()`; `ascendingSort`/`descendingSort` — свободные функции.
- `test.cpp` — проверяет, что `Sorter` переключается между
  `ascendingSort` и `descendingSort` и сортирует правильно.

## Ключевые идеи

1. **`std::function` — type erasure для callable.**
   `using SortFn = std::function<void(std::vector<int>&)>` —
   `Sorter` может хранить любую callable с этой сигнатурой:
   функцию, лямбду, функтор. Не нужен интерфейс `SortStrategy`.

2. **Стратегия — свободная функция.**
   `ascendingSort` и `descendingSort` — обычные функции.
   `s.setStrategy(ascendingSort)` — передаём функцию в
   `std::function`. Компилятор сам «стирает» тип.

3. **Смена стратегии в runtime.**
   `s.setStrategy(ascendingSort)` — сортировка по возрастанию.
   `s.setStrategy(descendingSort)` — по убыванию. `Sorter` не
   меняется.

4. **`std::function` vs `unique_ptr<SortStrategy>`.**
   В `cpp11/strategy/` `Sorter` хранит `unique_ptr<SortStrategy>`
   и вызывает `strategy_->sort(v)` через vtable. Здесь —
   `std::function`, который тоже использует type erasure, но без
   явного интерфейса. Оба варианта работают; `std::function`
   проще для лямбд, `unique_ptr` — для классов с состоянием.

5. **`std::function` копирует callable.**
   `Sorter` хранит `SortFn` по значению. Если callable большая
   (захватывает много данных), `std::function` может аллоцировать
   память в куче. Для маленьких лямбд работает SBO (Small Buffer
   Optimization).

## Ограничения

1. **`std::function` требует копируемости.**
   `std::function` не может хранить move-only callable (например,
   лямбду, захватившую `std::unique_ptr`). В C++23 для этого есть
   `std::move_only_function`. В примере стратегии — обычные
   функции, они копируемы.

2. **`std::function` и производительность.**
   `std::function` использует type erasure (vtable + возможная
   аллокация). Вызов дороже прямого. В горячих путях иногда лучше
   шаблон (static polymorphism) или `unique_ptr<SortStrategy>`.

3. **`std::function` и `const`.**
   `sort()` — `const`, но `strategy_` — `std::function`, который
   может менять состояние (если callable mutable). В примере
   `ascendingSort`/`descendingSort` — чистые функции, но в общем
   случае `const` не гарантирует отсутствие побочных эффектов.

## См. также

- [Strategy (C++11)](../../../cpp11/strategy/README.md) —
  классическая версия через `unique_ptr<SortStrategy>` и vtable.
- [Template Method](../../../cpp20/template_method/README.md) —
  фиксирует скелет алгоритма; Strategy выносит алгоритм в
  отдельный объект.
- [Type Erasure](../../../idioms/type_erasure/README.md) —
  `std::function` использует type erasure; контраст с явным
  интерфейсом.
- [docs/notes.md](../../../docs/notes.md) — заметки по `cpp20/`.