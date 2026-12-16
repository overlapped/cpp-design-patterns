# Bridge (C++20, `std::unique_ptr`)

Bridge в C++20 — тот же паттерн, но `Abstraction` хранит
**`std::unique_ptr<Implementor> impl_`** вместо сырого указателя.
`Abstraction(std::unique_ptr<Implementor> impl)` принимает владение
реализацией. Клиент создаёт `std::make_unique<CountingImpl>()`,
передаёт `std::move(impl)` в `Abstraction`. Абстракция владеет
реализацией — безопаснее, чем сырой указатель: нельзя забыть про
время жизни. Семантика та же: `operation()` делегирует
`impl_->operationImpl()`.

## Файлы

- `bridge.hpp` — `Implementor` (абстрактный с `operationImpl()`),
  `ConcreteImplementorA` (реализация), `Abstraction` (хранит
  `std::unique_ptr<Implementor> impl_`,
  `Abstraction(std::unique_ptr<Implementor>)` с `std::move`,
  `operation()` вызывает `impl_->operationImpl()`).
- `example.cpp` — `std::make_unique<CountingImpl>()`, сохраняет
  сырой указатель `raw = impl.get()`, передаёт `std::move(impl)` в
  `Abstraction`, вызывает `abs.operation()`, проверяет
  `raw->calls == 1`.
- `test.cpp` — GoogleTest: `OwnsImpl` — `std::make_unique<CountingImpl>()`,
  `raw = impl.get()`, `Abstraction abs(std::move(impl)); abs.operation();`
  — `raw->calls == 1`.

## Ключевые идеи

1. **Две иерархии — абстракция и реализация.**
   `Abstraction` — абстракция (что делать), `Implementor` —
   реализация (как делать). `Abstraction` хранит
   `unique_ptr<Implementor>` и делегирует ему `operationImpl()`. Это
   разделяет две иерархии: можно менять `Abstraction` и
   `Implementor` независимо.

2. **`std::unique_ptr` — владение реализацией.**
   `std::unique_ptr<Implementor> impl_` — абстракция владеет
   реализацией. `Abstraction(std::unique_ptr<Implementor> impl)` с
   `std::move(impl)` принимает владение. При уничтожении
   `Abstraction` уничтожается и реализация. Это безопаснее сырого
   указателя: нет висячих указателей, нет ручного управления
   временем жизни.

3. **`std::move` — передача владения.**
   `Abstraction abs(std::move(impl))` — `impl` перемещается в
   `abs.impl_`. После этого `impl` — `nullptr`. Если клиенту нужен
   доступ к реализации для проверки, он сохраняет сырой указатель
   `raw = impl.get()` до `std::move` (как в примере). Это
   стандартный паттерн при передаче `unique_ptr`.

4. **`std::make_unique` вместо `new`.**
   `std::make_unique<CountingImpl>()` — безопаснее и короче, чем
   `std::unique_ptr<CountingImpl>(new CountingImpl())`. Исключение
   при создании не приводит к утечке. Это единственное
   синтаксическое отличие от `cpp11/bridge/` в части создания.

5. **Bridge vs Adapter.**
   Adapter меняет интерфейс существующего класса, чтобы он
   соответствовал ожидаемому. Bridge разделяет абстракцию и
   реализацию **заранее**, чтобы они могли меняться независимо.
   Adapter — про совместимость, Bridge — про гибкость.

## Ограничения

1. **Bridge и владение (unique_ptr).**
   `Abstraction` владеет реализацией. Если реализация нужна
   нескольким абстракциям, `unique_ptr` не подходит — нужен
   `shared_ptr` или ссылка. В примере — единственный владелец,
   `unique_ptr` — правильный выбор.

2. **Bridge и `std::move` — необратимость.**
   `Abstraction abs(std::move(impl))` перемещает `impl` в `abs`.
   После этого `impl` — `nullptr`. Клиент не может использовать
   `impl` напрямую. Если нужен доступ, сохраняйте сырой указатель
   до `std::move`. Это неудобно, но безопасно.

3. **Bridge и производительность.**
   `operation()` вызывает `impl_->operationImpl()` — виртуальный
   вызов. Это O(1), но с накладными расходами на vtable. В горячих
   путях это может быть заметно. Альтернатива — шаблонный Bridge
   (static polymorphism) или CRTP.

4. **Bridge и расширяемость.**
   Добавление новой абстракции (`RefinedAbstraction`) требует
   наследника `Abstraction`. Добавление новой реализации
   (`ConcreteImplementorB`) требует наследника `Implementor`. Обе
   иерархии растут независимо. Это главное преимущество Bridge перед
   наследованием.

5. **Bridge и `const`.**
   `operation()` не `const`, потому что вызывает
   `operationImpl()`, который может менять состояние реализации.
   Если `operationImpl()` — `const`, `operation()` можно сделать
   `const`. В примере `operationImpl()` не `const` (меняет
   `calls`).

## Где это нужно в реальной жизни

1. **GUI и платформы.**
   `Window` (абстракция) и `WindowImpl` (реализация для Windows,
   macOS, Linux) — классический Bridge. `Window` содержит
   `unique_ptr<WindowImpl>` и делегирует `draw()`, `resize()`. Одна
   абстракция работает на разных платформах. Qt, wxWidgets
   используют Bridge.

2. **Драйверы устройств.**
   `Device` (абстракция) и `DeviceDriver` (реализация для разных
   устройств) — Bridge. `Device::read()` делегирует
   `driver->read()`. Одна абстракция работает с разными драйверами.

3. **Базы данных и ORM.**
   `Connection` (абстракция) и `Driver` (реализация для PostgreSQL,
   MySQL, SQLite) — Bridge. `Connection::query()` делегирует
   `driver->query()`. ORM (Hibernate, SQLAlchemy) используют Bridge
   для поддержки разных БД.

4. **Графические API.**
   `Shape` (абстракция) и `Renderer` (реализация для OpenGL,
   DirectX, Vulkan) — Bridge. `Shape::draw()` делегирует
   `renderer->draw()`. Игровые движки используют Bridge для
   поддержки разных API.

5. **Аудио и кодеки.**
   `AudioPlayer` (абстракция) и `Codec` (реализация для MP3, AAC,
   FLAC) — Bridge. `AudioPlayer::play()` делегирует
   `codec->decode()`. Медиаплееры используют Bridge.

6. **Сетевые протоколы.**
   `Channel` (абстракция) и `Transport` (реализация для TCP, UDP,
   QUIC) — Bridge. `Channel::send()` делегирует
   `transport->send()`. Сетевые библиотеки используют Bridge.

7. **Тестирование и моки.**
   В тестах Bridge позволяет подменить реализацию на мок:
   `CountingImpl` считает вызовы. Клиент работает с `Abstraction`,
   не зная о моке. Это упрощает тестирование.

## См. также

- [Bridge (C++11)](../../../cpp11/bridge/README.md) — тот же паттерн
  с сырым указателем `Implementor* impl_`: проще, но требует
  ручного управления временем жизни.
- [Adapter (C++20)](../../../cpp20/adapter/README.md) — меняет
  интерфейс; Bridge разделяет абстракцию и реализацию.
- [Strategy (C++20)](../../../cpp20/strategy/README.md) — тоже
  композиция, но для смены алгоритма; Bridge — для разделения
  иерархий.
- [State (C++20)](../../../cpp20/state/README.md) — меняет поведение
  по состоянию; Bridge — разделяет абстракцию и реализацию.
- [docs/notes.md](../../../docs/notes.md) — заметки по `cpp20/`.