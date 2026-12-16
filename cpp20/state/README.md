# State (C++20, `std::make_unique`)

State в C++20 — тот же классический паттерн, но с
`std::make_unique` вместо `std::unique_ptr<State>(new ...)`.
`Context` хранит `std::unique_ptr<State>`, состояния переключают друг
друга через `setState()`. Интерфейс `State` и наследники остаются —
меняется только синтаксис создания состояний.

## Файлы

- `state.hpp` — `State` (абстрактный с `handle(Context&)`),
  `ConcreteStateA`/`ConcreteStateB` (реализации, переключающие друг
  друга через `std::make_unique`), `Context` с
  `setState(std::unique_ptr<State>)` и `request()`.
- `example.cpp` — демонстрирует цикл A → B → A: два вызова
  `request()`.
- `test.cpp` — проверяет через `CountingState`, что `request()`
  действительно вызывает `handle()` активного состояния.

## Ключевые идеи

1. **`State` — абстрактный интерфейс.**
   `virtual void handle(Context& ctx) = 0` — контракт. Каждое
   состояние реализует его и решает, каким будет следующее состояние.

2. **`Context` хранит `unique_ptr<State>`.**
   `std::unique_ptr<State> state_` — владение явное. `setState()`
   принимает `unique_ptr` и перемещает его в `state_`. `request()`
   делегирует `state_->handle(*this)`.

3. **`std::make_unique` вместо `new`.**
   `ctx.setState(std::make_unique<ConcreteStateB>())` — безопаснее и
   короче, чем `std::unique_ptr<State>(new ConcreteStateB())`.
   Исключение при создании не приводит к утечке. Это единственное
   отличие от `cpp11/state/`.

4. **Переход — внутри состояния.**
   `ConcreteStateA::handle()` вызывает
   `ctx.setState(std::make_unique<ConcreteStateB>())`.
   `ConcreteStateB::handle()` — наоборот. Логика переходов живёт в
   состояниях, а не в `Context`.

5. **State vs Strategy.**
   Strategy меняет алгоритм **извне**. State меняет поведение **сам**
   — состояние переключает контекст в `handle()`. В
   `cpp20/strategy/` клиент выбирает стратегию через
   `std::function`; здесь клиент только вызывает `request()`.

## Ограничения

1. **State требует интерфейса.**
   `State` — абстрактный класс, `ConcreteStateA`/`ConcreteStateB` —
   наследники. Для каждого состояния нужен класс. `std::make_unique`
   упрощает синтаксис, но не убирает boilerplate интерфейса.

2. **State и производительность.**
   Виртуальный вызов `state_->handle(*this)` дороже прямого вызова.
   В горячих путях это может быть заметно.

3. **State и владение.**
   `unique_ptr<State>` — `Context` владеет состоянием. Если состояние
   нужно нескольким `Context`, придётся использовать `shared_ptr` или
   хранить ссылку. В примере состояние принадлежит одному `Context`.

4. **State и `const`.**
   `request()` не `const`, потому что `handle()` меняет состояние
   контекста через `setState()`. Это ожидаемо: State — про изменение
   поведения, а не про константность.

## См. также

- [State (C++11)](../../../cpp11/state/README.md) — тот же паттерн
  через `std::unique_ptr<State>(new ...)`: семантика та же, синтаксис
  длиннее.
- [Strategy (C++20)](../../../cpp20/strategy/README.md) — тоже про
  смену поведения, но стратегия выбирается извне через
  `std::function`, а состояние переключается само.
- [Template Method](../../../cpp20/template_method/README.md) —
  фиксирует скелет алгоритма; State меняет поведение по состоянию.
- [docs/notes.md](../../../docs/notes.md) — заметки по `cpp20/`.