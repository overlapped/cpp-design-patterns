# Strategy (C++11, классический)

Strategy — поведенческий паттерн: позволяет менять алгоритм
поведения объекта в runtime, не меняя его класс. Классическая
реализация — интерфейс `SortStrategy` с виртуальным `sort()`,
конкретные стратегии `AscendingSort`/`DescendingSort`, и `Sorter`,
который хранит `std::unique_ptr<SortStrategy>` и делегирует ему
`sort()`.

## Файлы

- `strategy.hpp` — `SortStrategy` (абстрактный с `sort()`),
  `AscendingSort`/`DescendingSort` (реализации), `Sorter` с
  `setStrategy(std::unique_ptr<SortStrategy>)` и `sort()`.
- `test.cpp` — проверяет, что `Sorter` переключается между
  стратегиями и сортирует по возрастанию/убыванию.

## Ключевые идеи

1. **`SortStrategy` — абстрактный интерфейс.**
   `virtual void sort(std::vector<int>&) const = 0` — контракт.
   `AscendingSort` и `DescendingSort` реализуют его по-разному.

2. **`Sorter` хранит `unique_ptr<SortStrategy>`.**
   `std::unique_ptr<SortStrategy> strategy_` — владение явное.
   `setStrategy()` принимает `unique_ptr` и перемещает его в
   `strategy_`. `sort()` делегирует `strategy_->sort(v)`.

3. **Смена стратегии в runtime.**
   `s.setStrategy(std::make_unique<AscendingSort>())` — теперь
   `Sorter` сортирует по возрастанию. `s.setStrategy(...)` — по
   убыванию. Класс `Sorter` не меняется.

4. **Strategy vs Template Method.**
   Template Method фиксирует скелет алгоритма в базовом классе.
   Strategy выносит алгоритм в отдельный объект, который можно
   заменить. Strategy гибче: можно менять поведение в runtime.

5. **`unique_ptr` — владение.**
   `Sorter` владеет стратегией. Если `Sorter` уничтожен,
   стратегия тоже уничтожена. Это отличается от `std::function`-
   версии (`cpp20/strategy/`), где `Sorter` хранит callable по
   значению (копирует его).

## Ограничения

1. **Strategy требует интерфейса.**
   `SortStrategy` — абстрактный класс, `AscendingSort`/
   `DescendingSort` — наследники. Это boilerplate: для каждой
   стратегии нужен класс. В `cpp20/strategy/` используется
   `std::function` — без интерфейса, но с type erasure.

2. **Strategy и производительность.**
   Виртуальный вызов `strategy_->sort(v)` дороже прямого вызова.
   В горячих путях это может быть заметно. `std::function`-версия
   тоже дороже, но без vtable.

3. **Strategy и владение.**
   `unique_ptr<SortStrategy>` — `Sorter` владеет стратегией. Если
   стратегия нужна нескольким `Sorter`, придётся использовать
   `shared_ptr` или хранить ссылку. В `std::function`-версии
   стратегия копируется в `Sorter` — это проще, но дороже.

## См. также

- [Strategy (C++20)](../../../cpp20/strategy/README.md) —
  альтернатива через `std::function`: без интерфейса, но с type
  erasure.
- [Template Method](../../../cpp11/template_method/README.md) —
  фиксирует скелет алгоритма; Strategy выносит алгоритм в
  отдельный объект.
- [State](../../../cpp11/state/README.md) — тоже про смену
  поведения, но состояние меняется само, а стратегия — извне.
- [docs/notes.md](../../../docs/notes.md) — заметки по `cpp11/`.