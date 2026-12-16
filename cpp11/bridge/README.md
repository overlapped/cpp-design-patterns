# Bridge (C++11, сырой указатель)

Bridge — структурный паттерн: разделяет абстракцию и её реализацию
так, чтобы они могли изменяться независимо. В примере —
`Abstraction` (абстракция) хранит **сырой указатель** `Implementor*
impl_` и делегирует `operation()` в `impl_->operationImpl()`.
`ConcreteImplementorA` — конкретная реализация. Клиент создаёт
`Implementor` отдельно и передаёт его в `Abstraction(&impl)`.
`Abstraction` не владеет реализацией — временем жизни управляет
клиент. В C++11-версии это простейший вариант: без `unique_ptr`,
без `std::move`.

## Файлы

- `bridge.hpp` — `Implementor` (абстрактный с `operationImpl()`),
  `ConcreteImplementorA` (реализация), `Abstraction` (хранит
  `Implementor* impl_`, `operation()` вызывает
  `impl_->operationImpl()`).
- `example.cpp` — `StringImpl : Implementor` (пишет `"impl"` в
  `result`), `Abstraction abs(&impl); abs.operation();` — проверяет
  `impl.result == "impl"`.
- `test.cpp` — GoogleTest: `DelegatesToImpl` — `CountingImpl`
  (считает вызовы), `Abstraction abs(&impl); abs.operation();` —
  `impl.calls == 1`.

## Ключевые идеи

1. **Две иерархии — абстракция и реализация.**
   `Abstraction` — абстракция (что делать), `Implementor` —
   реализация (как делать). `Abstraction` хранит `Implementor*` и
   делегирует ему `operationImpl()`. Это разделяет две иерархии:
   можно менять `Abstraction` (добавлять `RefinedAbstraction`) и
   `Implementor` (добавлять `ConcreteImplementorB`) независимо.

2. **Композиция вместо наследования.**
   `Abstraction` **содержит** `Implementor*`, а не наследует от
   `Implementor`. Это позволяет комбинировать любую абстракцию с
   любой реализацией в runtime: `Abstraction(&implA)`,
   `Abstraction(&implB)`. Наследование зафиксировало бы связь на
   этапе компиляции.

3. **Сырой указатель — не владение.**
   `Implementor* impl_` — сырой указатель. `Abstraction` не владеет
   реализацией. Клиент создаёт `StringImpl impl` на стеке и передаёт
   `&impl` в `Abstraction`. `impl` живёт дольше `Abstraction`. Это
   простейший вариант, но требует дисциплины: если `impl` уничтожен
   раньше `Abstraction`, — висячий указатель.

4. **`virtual ~Abstraction()` — полиморфное уничтожение.**
   `Abstraction` имеет виртуальный деструктор, чтобы наследники
   (`RefinedAbstraction`) корректно уничтожались через
   `Abstraction*`. В примере наследников нет, но деструктор
   виртуальный — хорошая практика.

5. **Bridge vs Adapter.**
   Adapter меняет интерфейс существующего класса, чтобы он
   соответствовал ожидаемому. Bridge разделяет абстракцию и
   реализацию **заранее**, чтобы они могли меняться независимо.
   Adapter — про совместимость, Bridge — про гибкость.

## Ограничения

1. **Bridge и владение (сырой указатель).**
   `Implementor* impl_` — не владеет. Если реализация уничтожена
   раньше абстракции, — висячий указатель. Клиент должен
   гарантировать время жизни. В C++20-версии `Abstraction` хранит
   `std::unique_ptr<Implementor> impl_` — владеет реализацией, что
   безопаснее, но требует `std::move` при создании.

2. **Bridge и производительность.**
   `operation()` вызывает `impl_->operationImpl()` — виртуальный
   вызов. Это O(1), но с накладными расходами на vtable. В горячих
   путях это может быть заметно. Альтернатива — шаблонный Bridge
   (static polymorphism) или CRTP.

3. **Bridge и расширяемость.**
   Добавление новой абстракции (`RefinedAbstraction`) требует
   наследника `Abstraction`. Добавление новой реализации
   (`ConcreteImplementorB`) требует наследника `Implementor`. Обе
   иерархии растут независимо. Это главное преимущество Bridge перед
   наследованием.

4. **Bridge и `const`.**
   `operation()` не `const`, потому что вызывает
   `operationImpl()`, который может менять состояние реализации.
   Если `operationImpl()` — `const`, `operation()` можно сделать
   `const`. В примере `operationImpl()` не `const` (меняет
   `result`/`calls`).

5. **Bridge и `virtual ~Abstraction()`.**
   Виртуальный деструктор нужен, если `Abstraction` используется
   полиморфно (через `Abstraction*`). В примере — не используется,
   но деструктор виртуальный. Если бы деструктор был не виртуальным,
   удаление `RefinedAbstraction` через `Abstraction*` было бы UB.

## Где это нужно в реальной жизни

1. **GUI и платформы.**
   `Window` (абстракция) и `WindowImpl` (реализация для Windows,
   macOS, Linux) — классический Bridge. `Window` содержит
   `WindowImpl*` и делегирует `draw()`, `resize()`. Одна абстракция
   работает на разных платформах. Qt, wxWidgets используют Bridge.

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

- [Bridge (C++20)](../../../cpp20/bridge/README.md) — тот же паттерн
  с `std::unique_ptr<Implementor> impl_`: владение реализацией,
  безопаснее, но требует `std::move`.
- [Adapter (C++11)](../../../cpp11/adapter/README.md) — меняет
  интерфейс; Bridge разделяет абстракцию и реализацию.
- [Strategy (C++11)](../../../cpp11/strategy/README.md) — тоже
  композиция, но для смены алгоритма; Bridge — для разделения
  иерархий.
- [State (C++11)](../../../cpp11/state/README.md) — меняет поведение
  по состоянию; Bridge — разделяет абстракцию и реализацию.
- [docs/notes.md](../../../docs/notes.md) — заметки по `cpp11/`.