# Factory Method (C++20, `std::make_unique` и `makeCreator`)

Factory Method в C++20 — тот же паттерн с двумя улучшениями:
`createDocument()` использует `std::make_unique` вместо
`std::unique_ptr<Document>(new ...)`, а выбор создателя
централизован в функции `makeCreator(DocType)`. Клиент вызывает
`makeCreator(DocType::Word)` и получает `unique_ptr<DocumentCreator>`,
не зная конкретный класс создателя. Это упрощает клиентский код и
делает выбор типа явным.

## Файлы

- `factory_method.hpp` — `Document` (абстрактный с `type()`),
  `PdfDocument`/`WordDocument` (реализации), `DocumentCreator`
  (`create()` вызывает `createDocument()`, `createDocument()` —
  чисто виртуальный), `PdfCreator`/`WordCreator` (реализации
  `createDocument()` через `std::make_unique`), `enum class
  DocType { Pdf, Word }`, `makeCreator(DocType)` — фабричная
  функция, возвращающая `unique_ptr<DocumentCreator>`.
- `example.cpp` — `makeCreator(DocType::Word)`, `create()`,
  проверяет `doc->type() == "Word"`.
- `test.cpp` — GoogleTest: `ViaEnum` (через `makeCreator` для PDF и
  Word) и `DirectCreator` (прямое создание `PdfCreator`).

## Ключевые идеи

1. **`DocumentCreator::create()` — шаблонный метод.**
   `create()` — не виртуальный, вызывает виртуальный
   `createDocument()`. Это позволяет добавить общую логику
   (пост-обработку, логирование, кэширование) в `create()`, не
   дублируя её в каждом создателе.

2. **`createDocument()` — фабричный метод.**
   `virtual std::unique_ptr<Document> createDocument() = 0` —
   контракт. Каждый конкретный создатель решает, какой документ
   создать. `PdfCreator` возвращает `PdfDocument`, `WordCreator` —
   `WordDocument`.

3. **`std::make_unique` вместо `new`.**
   `std::make_unique<PdfDocument>()` — безопаснее и короче, чем
   `std::unique_ptr<Document>(new PdfDocument())`. Исключение при
   создании не приводит к утечке. Это единственное синтаксическое
   отличие от `cpp11/factory_method/` в части создания продукта.

4. **`makeCreator(DocType)` — централизованный выбор.**
   `inline std::unique_ptr<DocumentCreator> makeCreator(DocType t)`
   — фабричная функция, которая по enum выбирает конкретного
   создателя. Клиент пишет `makeCreator(DocType::Word)` вместо
   `std::make_unique<WordCreator>()`. Это упрощает клиентский код и
   делает выбор типа явным. В C++11-версии такой функции не было —
   клиент создавал создателя напрямую.

5. **`enum class DocType` — типобезопасный выбор.**
   `enum class DocType { Pdf, Word }` — scoped enum, не
   преобразуется неявно в `int`. `switch` в `makeCreator()`
   покрывает все случаи; если добавить новый тип, компилятор
   предупредит о непокрытом `case` (с `-Wswitch`).

## Ограничения

1. **Factory Method требует наследников.**
   Для каждого продукта нужен свой создатель: `PdfCreator`,
   `WordCreator`. Это boilerplate: два класса на продукт.
   `makeCreator(DocType)` упрощает выбор, но не убирает наследников.

2. **`makeCreator` и расширяемость.**
   Добавление нового продукта требует нового `case` в
   `makeCreator()`. Это нарушает Open/Closed Principle: функция
   `makeCreator` меняется при добавлении типа. Альтернатива —
   реестр фабрик (`std::unordered_map<DocType,
   std::function<unique_ptr<DocumentCreator>()>>`), но это
   усложняет код.

3. **Factory Method и производительность.**
   Виртуальный вызов `createDocument()` — O(1), но с накладными
   расходами на vtable. `makeCreator` добавляет ещё один
   виртуальный вызов (через `unique_ptr<DocumentCreator>`).
   В горячих путях это может быть заметно.

4. **Factory Method и владение.**
   `unique_ptr<Document>` — клиент владеет продуктом.
   `unique_ptr<DocumentCreator>` — клиент владеет создателем.
   Если продукт нужен нескольким владельцам, используйте
   `shared_ptr`. В примере — единственный владелец.

5. **`makeCreator` и `nullptr`.**
   `makeCreator` возвращает `nullptr`, если `DocType` не покрыт
   `switch`. В примере все случаи покрыты, но при добавлении нового
   типа без `case` вернётся `nullptr` — клиент должен проверить.
   Альтернатива — `std::optional` или исключение.

## Где это нужно в реальной жизни

1. **Кросс-платформенные GUI-фреймворки.**
   Qt, wxWidgets, GTK используют Factory Method для создания
   виджетов: `QApplication::createWidget()` возвращает
   платформозависимый виджет (Windows, macOS, Linux). Клиент
   работает с абстрактным `QWidget`, не зная конкретный тип.
   `makeCreator(DocType)` — модель выбора платформы.

2. **Парсеры и декодеры.**
   Библиотеки для работы с форматами (PDF, DOCX, HTML) используют
   Factory Method: `DocumentCreator` создаёт нужный парсер в
   зависимости от формата. Клиент вызывает `create()` и работает с
   абстрактным `Document`. `makeCreator(DocType)` — модель выбора
   формата.

3. **ORM и базы данных.**
   ORM-фреймворки (Hibernate, SQLAlchemy) используют Factory Method
   для создания соединений: `ConnectionFactory::create()` возвращает
   соединение к конкретной БД (PostgreSQL, MySQL, SQLite). Клиент
   работает с абстрактным `Connection`.

4. **Логирование.**
   Библиотеки логирования (spdlog, log4cpp) используют Factory
   Method для создания логгеров: `LoggerFactory::create()` возвращает
   логгер с нужным sink (консоль, файл, сеть). Клиент работает с
   абстрактным `Logger`.

5. **Игровые движки и сущности.**
   В играх Factory Method создаёт врагов, оружие, уровни:
   `EnemyFactory::create()` возвращает конкретный тип врага (гоблин,
   орк, дракон). Клиент работает с абстрактным `Enemy`.
   `makeCreator(DocType)` — модель выбора типа врага.

6. **DI-контейнеры и фабрики.**
   DI-контейнеры (Spring, Dagger) используют Factory Method для
   создания зависимостей: `BeanFactory::getBean()` возвращает
   экземпляр нужного типа. Клиент не знает, как создаётся объект.

7. **Тестирование и моки.**
   В тестах Factory Method позволяет подменить реальный продукт на
   мок: `MockCreator::createDocument()` возвращает `MockDocument`.
   Клиентский код не меняется — он работает с абстрактным
   `DocumentCreator`. `makeCreator` можно параметризовать для
   тестового режима.

## См. также

- [Factory Method (C++11)](../../../cpp11/factory_method/README.md) —
  тот же паттерн с `std::unique_ptr<Document>(new ...)`: семантика
  та же, синтаксис длиннее, `makeCreator` нет.
- [Abstract Factory (C++20)](../../../cpp20/abstract_factory/README.md) —
  создаёт семейство продуктов; Factory Method — один продукт.
- [Builder (C++20)](../../../cpp20/builder/README.md) — пошаговое
  создание сложного объекта; Factory Method — одношаговое создание.
- [Prototype (C++20)](../../../cpp20/prototype/README.md) — копирует
  существующий объект; Factory Method — создаёт новый.
- [docs/notes.md](../../../docs/notes.md) — заметки по `cpp20/`.