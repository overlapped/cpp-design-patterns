# State (C++11, классический)

State — поведенческий паттерн: объект меняет поведение при изменении
внутреннего состояния. Классическая реализация — интерфейс `State` с
виртуальным `handle(Context&)`, конкретные состояния
`ConcreteStateA`/`ConcreteStateB`, и `Context`, который хранит
`std::unique_ptr<State>` и делегирует ему `request()`. Состояния сами
переключают контекст на следующее состояние через `setState()`.

## Файлы

- `state.hpp` — `State` (абстрактный с `handle(Context&)`),
  `ConcreteStateA`/`ConcreteStateB` (реализации, переключающие друг
  друга), `Context` с `setState(std::unique_ptr<State>)` и `request()`.
- `example.cpp` — демонстрирует цикл A → B → A: два вызова
  `request()`.
- `test.cpp` — проверяет через `CountingState`, что `request()`
  действительно вызывает `handle()` активного состояния.

## Ключевые идеи

1. **`State` — абстрактный интерфейс.**
   `virtual void handle(Context& ctx) = 0` — контракт. Каждое
   состояние реализует его по-своему и решает, каким будет следующее
   состояние.

2. **`Context` хранит `unique_ptr<State>`.**
   `std::unique_ptr<State> state_` — владение явное. `setState()`
   принимает `unique_ptr` и перемещает его в `state_`. `request()`
   делегирует `state_->handle(*this)`.

3. **Переход — внутри состояния.**
   `ConcreteStateA::handle()` вызывает
   `ctx.setState(std::unique_ptr<State>(new ConcreteStateB()))`.
   `ConcreteStateB::handle()` — наоборот. Логика переходов живёт в
   состояниях, а не в `Context` — `Context` свободен от `if`/`switch`
   по состояниям.

4. **State vs Strategy.**
   Strategy меняет алгоритм **извне** (клиент вызывает
   `setStrategy()`). State меняет поведение **сам** — состояние
   переключает контекст в `handle()`. В `cpp11/strategy/` клиент
   выбирает стратегию; здесь клиент только вызывает `request()`.

5. **`unique_ptr` — владение.**
   `Context` владеет текущим состоянием. При `setState()` старое
   состояние уничтожается, новое становится текущим. Если `Context`
   уничтожен, состояние тоже уничтожено.

## Ограничения

1. **State требует интерфейса.**
   `State` — абстрактный класс, `ConcreteStateA`/`ConcreteStateB` —
   наследники. Для каждого состояния нужен класс. В
   `cpp20/state/` используется `std::make_unique` — синтаксис проще,
   но интерфейс тот же.

2. **State и производительность.**
   Виртуальный вызов `state_->handle(*this)` дороже прямого вызова.
   В горячих путях это может быть заметно. Альтернатива —
   `std::function`-версия (без vtable, но с type erasure).

3. **State и владение.**
   `unique_ptr<State>` — `Context` владеет состоянием. Если состояние
   нужно нескольким `Context`, придётся использовать `shared_ptr` или
   хранить ссылку. В примере состояние принадлежит одному `Context`.

4. **State и `const`.**
   `request()` не `const`, потому что `handle()` меняет состояние
   контекста через `setState()`. Это ожидаемо: State — про изменение
   поведения, а не про константность.

## См. также

- [State (C++20)](../../../cpp20/state/README.md) — тот же паттерн
  через `std::make_unique`: синтаксис проще, семантика та же.
- [Strategy (C++11)](../../../cpp11/strategy/README.md) — тоже про
  смену поведения, но стратегия выбирается извне, а состояние
  переключается само.
- [Template Method](../../../cpp11/template_method/README.md) —
  фиксирует скелет алгоритма; State меняет поведение по состоянию.
- [docs/notes.md](../../../docs/notes.md) — заметки по `cpp11/`.