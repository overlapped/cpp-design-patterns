# Abstract Factory (C++20, `std::make_unique`)

Abstract Factory в C++20 — тот же паттерн с кросс-платформенным GUI,
но создание продуктов использует `std::make_unique` вместо
`std::unique_ptr<Button>(new ...)`. `WinFactory::createButton()`
возвращает `std::make_unique<WinButton>()`, `createCheckbox()` —
`std::make_unique<WinCheckbox>()`. Синтаксис короче и безопаснее:
исключение при создании не приводит к утечке. Семантика и интерфейс
идентичны C++11-версии. В `example.cpp` используется `MacFactory`
вместо `WinFactory` — это не отличие паттерна, а просто другой
пример.

## Файлы

- `abstract_factory.hpp` — `Button`/`Checkbox` (абстрактные продукты
  с `click()`/`check()`), `WinButton`/`MacButton`/`WinCheckbox`/
  `MacCheckbox` (реализации), `GUIFactory` (абстрактная фабрика с
  `createButton()`/`createCheckbox()`), `WinFactory`/`MacFactory`
  (конкретные фабрики, создающие продукты через
  `std::make_unique`).
- `example.cpp` — `MacFactory f; auto b = f.createButton(); auto c =
  f.createCheckbox();` — проверяет `b && c`.
- `test.cpp` — GoogleTest: `CreatesFamily` (WinFactory создаёт
  Button и Checkbox) и `MacFamily` (MacFactory создаёт Button и
  Checkbox).

## Ключевые идеи

1. **Абстрактная фабрика создаёт семейство продуктов.**
   `GUIFactory` имеет два метода: `createButton()` и
   `createCheckbox()`. `WinFactory` создаёт `WinButton` +
   `WinCheckbox`, `MacFactory` — `MacButton` + `MacCheckbox`.
   Клиент получает согласованное семейство продуктов: кнопка и
   чекбокс одной платформы.

2. **Продукты — абстрактные классы.**
   `Button` и `Checkbox` — абстрактные с `click()`/`check()`.
   Клиент работает с `unique_ptr<Button>` и `unique_ptr<Checkbox>`,
   не зная конкретных типов. Это полиморфизм: `b->click()` вызывает
   реализацию конкретной кнопки.

3. **`std::make_unique` вместо `new`.**
   `std::make_unique<WinButton>()` — безопаснее и короче, чем
   `std::unique_ptr<Button>(new WinButton())`. Исключение при
   создании не приводит к утечке. Это единственное синтаксическое
   отличие от `cpp11/abstract_factory/`.

4. **Конкретные фабрики — наследники `GUIFactory`.**
   `WinFactory : public GUIFactory` и `MacFactory : public
   GUIFactory` реализуют `createButton()`/`createCheckbox()`. Клиент
   работает с `GUIFactory&` и не знает, какая платформа
   используется. Подмена фабрики меняет всё семейство продуктов.

5. **Abstract Factory vs Factory Method.**
   Factory Method создаёт **один** продукт через наследование.
   Abstract Factory создаёт **семейство** продуктов через
   композицию. В примере — Abstract Factory: `GUIFactory` создаёт
   и кнопку, и чекбокс.

## Ограничения

1. **Abstract Factory и расширяемость.**
   Добавление нового продукта (например, `createSlider()`)
   требует изменения `GUIFactory` и всех конкретных фабрик. Это
   нарушает Open/Closed Principle: интерфейс фабрики меняется при
   добавлении продукта. Альтернатива — отдельные фабрики для
   каждого продукта или реестр фабрик.

2. **Abstract Factory и производительность.**
   Каждый `create*()` — виртуальный вызов + аллокация в куче.
   Для большого числа продуктов это может быть заметно.
   Альтернатива — пул продуктов или `std::variant`. В примере —
   единичные продукты.

3. **Abstract Factory и владение.**
   `unique_ptr<Button>` — клиент владеет продуктом. Если продукт
   нужен нескольким владельцам, используйте `shared_ptr`. В
   примере — единственный владелец.

4. **Abstract Factory и `const`.**
   `createButton()`/`createCheckbox()` — не `const`, потому что
   создают новые объекты (могут менять состояние фабрики, например,
   счётчик созданных продуктов). В примере фабрики не имеют
   состояния, но методы не помечены `const` — это упрощение.

5. **Abstract Factory и `std::make_unique` с наследниками.**
   `std::make_unique<WinButton>()` возвращает
   `unique_ptr<WinButton>`, который неявно преобразуется в
   `unique_ptr<Button>` (наследование). Это работает, потому что
   `WinButton` наследует `Button`. В C++11 `new WinButton()` делал
   то же самое, но синтаксис был длиннее.

## Где это нужно в реальной жизни

1. **Кросс-платформенные GUI.**
   Qt, wxWidgets, GTK используют Abstract Factory для создания
   виджетов: `QApplication::createButton()` возвращает
   платформозависимую кнопку (Windows, macOS, Linux). Клиент
   работает с абстрактным `QPushButton`, не зная о платформе.
   `WinFactory`/`MacFactory` — модель выбора платформы.

2. **Темы оформления.**
   В веб-фреймворках (Material UI, Bootstrap) Abstract Factory
   создаёт семейство компонентов для темы: `DarkThemeFactory`
   создаёт тёмные кнопки, поля, чекбоксы; `LightThemeFactory` —
   светлые. Переключение темы — замена фабрики.

3. **Базы данных и ORM.**
   ORM (Hibernate, SQLAlchemy) используют Abstract Factory для
   создания семейства объектов для конкретной БД:
   `PostgresFactory` создаёт `PostgresConnection`,
   `PostgresQuery`, `PostgresTransaction`; `MySQLFactory` — свои.
   Клиент работает с абстрактными `Connection`/`Query`, не зная о
   БД.

4. **Игровые движки и платформы.**
   В играх Abstract Factory создаёт семейство объектов для
   платформы: `PCFactory` создаёт `PCInput`, `PCRenderer`,
   `PCAudio`; `ConsoleFactory` — свои. Клиент работает с
   абстрактными `Input`/`Renderer`/`Audio`, не зная о платформе.

5. **Документы и форматы.**
   Библиотеки для работы с документами используют Abstract Factory
   для создания семейства объектов для формата: `PDFFactory`
   создаёт `PDFPage`, `PDFText`, `PDFImage`; `DOCXFactory` — свои.
   Клиент работает с абстрактными `Page`/`Text`/`Image`, не зная о
   формате.

6. **Сетевые протоколы.**
   Сетевые библиотеки используют Abstract Factory для создания
   семейства объектов для протокола: `TCPFactory` создаёт
   `TCPSocket`, `TCPStream`, `TCPListener`; `UDPFactory` — свои.
   Клиент работает с абстрактными `Socket`/`Stream`, не зная о
   протоколе.

7. **Тестирование и моки.**
   В тестах Abstract Factory позволяет подменить всё семейство
   продуктов на моки: `MockGUIFactory` создаёт `MockButton` и
   `MockCheckbox`. Клиент работает с `GUIFactory`, не зная о моке.
   Это упрощает тестирование.

## См. также

- [Abstract Factory (C++11)](../../../cpp11/abstract_factory/README.md) —
  тот же паттерн через `std::unique_ptr<Button>(new ...)`:
  семантика та же, синтаксис длиннее.
- [Factory Method (C++20)](../../../cpp20/factory_method/README.md) —
  создаёт один продукт; Abstract Factory — семейство продуктов.
- [Builder (C++20)](../../../cpp20/builder/README.md) — пошаговое
  создание сложного объекта; Abstract Factory — семейство
  продуктов.
- [Prototype (C++20)](../../../cpp20/prototype/README.md) — копирует
  существующий объект; Abstract Factory — создаёт новый.
- [docs/notes.md](../../../docs/notes.md) — заметки по `cpp20/`.