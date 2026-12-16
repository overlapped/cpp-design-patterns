# Adapter (C++11, классический)

Adapter — структурный паттерн: позволяет объектам с несовместимыми
интерфейсами работать вместе. В примере — **адаптер принтера**:
`Printer` — целевой интерфейс с `print()`, `LegacyPrinter` —
сторонний класс с несовместимым методом `printLegacy()`,
`LegacyPrinterAdapter` наследует `Printer` и хранит `LegacyPrinter
legacy_` по значению, делегируя `print()` в
`legacy_.printLegacy()`. Клиент работает с `Printer` и не знает, что
внутри `LegacyPrinter`. C++11 и C++20 версии в этом примере
**практически идентичны** — отличаются только `#include
<string_view>` и сравнением с `std::string_view` в `example.cpp`;
сам `adapter.hpp` одинаков.

## Файлы

- `adapter.hpp` — `Printer` (абстрактный с `print() const`),
  `LegacyPrinter` (`printLegacy() const` возвращает `"legacy"`),
  `LegacyPrinterAdapter : Printer` (хранит `LegacyPrinter legacy_` по
  значению, `print()` делегирует `legacy_.printLegacy()`).
- `example.cpp` — `LegacyPrinter legacy; LegacyPrinterAdapter
  adapter(legacy);` — проверяет `adapter.print() == "legacy"`.
- `test.cpp` — GoogleTest: `AdaptsLegacyInterface` — `EXPECT_EQ(a.print(),
  "legacy")`.

## Ключевые идеи

1. **Adapter реализует целевой интерфейс.**
   `LegacyPrinterAdapter : public Printer` — адаптер является
   `Printer`. Клиент работает с `Printer&` и не знает, что внутри
   `LegacyPrinter`. Это ключевое свойство Adapter: подмена
   прозрачна.

2. **Композиция, а не наследование.**
   `LegacyPrinterAdapter` хранит `LegacyPrinter legacy_` по
   значению — адаптер **содержит** адаптируемый объект. Это
   композиция: адаптер делегирует вызовы `legacy_.printLegacy()`.
   Наследование от `LegacyPrinter` + `Printer` (множественное)
   потребовало бы, чтобы `LegacyPrinter` был спроектирован для
   наследования, и усложнило бы код. Композиция — гибче.

3. **`print()` делегирует `printLegacy()`.**
   `std::string print() const override { return
   legacy_.printLegacy(); }` — адаптер переводит вызов `print()` в
   вызов `printLegacy()`. Клиент вызывает `print()`, не зная о
   несовместимом интерфейсе `LegacyPrinter`.

4. **`const LegacyPrinter&` в конструкторе.**
   `explicit LegacyPrinterAdapter(const LegacyPrinter& l) :
   legacy_(l) {}` — адаптер копирует `LegacyPrinter` в поле
   `legacy_`. Это означает, что изменения в исходном `legacy` не
   влияют на адаптер. Если нужно разделять состояние, храните
   ссылку/указатель. В примере — копия, проще всего.

5. **Adapter vs Bridge.**
   Adapter меняет интерфейс **существующего** класса, чтобы он
   соответствовал ожидаемому. Bridge разделяет абстракцию и
   реализацию **заранее**, чтобы они могли меняться независимо.
   Adapter — про совместимость, Bridge — про гибкость.

## Ограничения

1. **Adapter и владение.**
   `LegacyPrinter legacy_` — адаптер владеет копией
   `LegacyPrinter`. Если `LegacyPrinter` большой или его нужно
   разделять между адаптерами, копирование дорого. Альтернатива —
   хранить `const LegacyPrinter&` или `std::shared_ptr`. В примере
   `LegacyPrinter` маленький (только метод), копия дешёвая.

2. **Adapter и `const`.**
   `print()` — `const`, потому что не меняет адаптер.
   `legacy_.printLegacy()` вызывается на `const LegacyPrinter&` —
   это допустимо, потому что `printLegacy()` — `const`. Если бы
   `printLegacy()` была не-`const`, вызов не скомпилировался бы.

3. **Adapter и производительность.**
   `print()` вызывает `legacy_.printLegacy()` — виртуальный вызов
   (через `Printer`) + обычный вызов. Это O(1), но с накладными
   расходами на vtable. В горячих путях это может быть заметно.
   Альтернатива — шаблонный Adapter (static polymorphism) или
   CRTP.

4. **Adapter и `std::string` vs `std::string_view`.**
   В C++11-версии `print()` возвращает `std::string` — копирует
   строку. В C++20-версии — тоже `std::string`, но `example.cpp`
   сравнивает с `std::string_view` (C++17), что избегает
   копирования при сравнении. В `test.cpp` — `EXPECT_EQ` с
   `"legacy"`, который работает и с `std::string`, и с
   `std::string_view`.

5. **Adapter и множественное наследование.**
   Альтернатива композиции — множественное наследование:
   `class LegacyPrinterAdapter : public Printer, private
   LegacyPrinter`. Это работает, но требует, чтобы
   `LegacyPrinter` был спроектирован для наследования (виртуальный
   деструктор, отсутствие финальности). Композиция — гибче и не
   требует изменений в `LegacyPrinter`.

## Где это нужно в реальной жизни

1. **Интеграция сторонних библиотек.**
   Сторонняя библиотека (например, `LegacyPrinter`) имеет
   несовместимый интерфейс. Adapter оборачивает её и предоставляет
   ожидаемый интерфейс (`Printer`). Клиентский код не меняется.
   Это самая частая причина использования Adapter.

2. **Миграция с устаревшего API.**
   При переходе на новый API (например, с `printLegacy()` на
   `print()`) Adapter позволяет постепенно мигрировать: старый код
   работает через адаптер, новый — напрямую. Это уменьшает риск
   при рефакторинге.

3. **Кросс-платформенные GUI.**
   Qt/wxWidgets используют Adapter для адаптации платформенных
   виджетов (Windows `HWND`, macOS `NSView`) к общему интерфейсу
   `QWidget`. Клиент работает с `QWidget`, не зная о платформе.

4. **Базы данных и ORM.**
   ORM (Hibernate, SQLAlchemy) используют Adapter для адаптации
   разных драйверов БД (PostgreSQL, MySQL, SQLite) к общему
   интерфейсу `Connection`. Клиент работает с `Connection`, не
   зная о конкретной БД.

5. **Сетевые протоколы.**
   Adapter адаптирует разные транспортные протоколы (TCP, UDP,
   QUIC) к общему интерфейсу `Transport`. Клиент работает с
   `Transport`, не зная о протоколе.

6. **Форматы данных.**
   Adapter адаптирует разные форматы (JSON, XML, YAML) к общему
   интерфейсу `Parser`. Клиент работает с `Parser`, не зная о
   формате. Это упрощает поддержку нескольких форматов.

7. **Тестирование и моки.**
   В тестах Adapter позволяет подменить реальный объект на мок:
   `MockPrinterAdapter` реализует `Printer` и возвращает заданные
   значения. Клиент работает с `Printer`, не зная о моке. Это
   упрощает тестирование.

## См. также

- [Adapter (C++20)](../../../cpp20/adapter/README.md) — тот же
  паттерн; в примере отличается только `std::string_view` в
  `example.cpp`.
- [Bridge (C++11)](../../../cpp11/bridge/README.md) — разделяет
  абстракцию и реализацию заранее; Adapter — адаптирует
  существующий интерфейс.
- [Decorator (C++11)](../../../cpp11/decorator/README.md) — тоже
  оборачивает объект, но добавляет поведение, а не меняет
  интерфейс.
- [Facade (C++11)](../../../cpp11/facade/README.md) — упрощает
  интерфейс подсистемы; Adapter — приводит интерфейс к ожидаемому.
- [docs/notes.md](../../../docs/notes.md) — заметки по `cpp11/`.