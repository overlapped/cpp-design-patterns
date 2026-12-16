# Factory Method (C++11, классический)

Factory Method — порождающий паттерн: определяет интерфейс для
создания объекта, но позволяет подклассам решать, какой класс
инстанцировать. В примере — `DocumentCreator` с шаблонным методом
`create()`, который вызывает виртуальный `createDocument()`.
`PdfCreator` создаёт `PdfDocument`, `WordCreator` — `WordDocument`.
Клиент работает с `DocumentCreator` и `Document`, не зная конкретных
типов. В C++11-версии `createDocument()` возвращает
`std::unique_ptr<Document>(new PdfDocument())`.

## Файлы

- `factory_method.hpp` — `Document` (абстрактный с `type()`),
  `PdfDocument`/`WordDocument` (реализации), `DocumentCreator`
  (`create()` вызывает `createDocument()`, `createDocument()` —
  чисто виртуальный), `PdfCreator`/`WordCreator` (реализации
  `createDocument()`).
- `example.cpp` — `PdfCreator pc; auto d = pc.create();` проверяет
  `d->type() == "PDF"`.
- `test.cpp` — GoogleTest: `CreatesPdf` и `CreatesWord` — проверяют
  тип созданного документа.

## Ключевые идеи

1. **`DocumentCreator::create()` — шаблонный метод.**
   `create()` — не виртуальный, вызывает виртуальный
   `createDocument()`. Это позволяет добавить общую логику
   (пост-обработку, логирование, кэширование) в `create()`, не
   дублируя её в каждом создателе. В примере пост-обработка
   закомментирована, но место для неё есть.

2. **`createDocument()` — фабричный метод.**
   `virtual std::unique_ptr<Document> createDocument() = 0` —
   контракт. Каждый конкретный создатель решает, какой документ
   создать. `PdfCreator` возвращает `PdfDocument`, `WordCreator` —
   `WordDocument`.

3. **`Document` — продукт.**
   `Document` — абстрактный класс с `type()`. Клиент работает с
   `std::unique_ptr<Document>` и не знает конкретный тип. Это
   полиморфизм: `d->type()` вызывает реализацию конкретного
   документа.

4. **`unique_ptr<Document>` — владение.**
   `create()` возвращает `std::unique_ptr<Document>` — клиент
   владеет документом. Создатель не хранит ссылку на продукт.
   Это отличается от Abstract Factory, где фабрика может управлять
   временем жизни продуктов.

5. **Factory Method vs Abstract Factory.**
   Factory Method создаёт **один** продукт через наследование
   (каждый создатель — свой продукт). Abstract Factory создаёт
   **семейство** продуктов через композицию (одна фабрика — много
   продуктов). В примере — Factory Method.

## Ограничения

1. **Factory Method требует наследников.**
   Для каждого продукта нужен свой создатель: `PdfCreator`,
   `WordCreator`. Это boilerplate: два класса на продукт. В
   C++20-версии добавлена функция `makeCreator(DocType)` —
   упрощает выбор создателя, но не убирает наследников.

2. **Factory Method и `new`.**
   В C++11-версии `std::unique_ptr<Document>(new PdfDocument())` —
   если `new` бросит исключение, утечки не будет (unique_ptr ещё не
   создан), но синтаксис длиннее. В C++20-версии —
   `std::make_unique<PdfDocument>()`, безопаснее и короче.

3. **Factory Method и производительность.**
   Виртуальный вызов `createDocument()` — O(1), но с накладными
   расходами на vtable. В горячих путях это может быть заметно.
   Альтернатива — шаблонный фабричный метод (static polymorphism)
   или `std::function`.

4. **Factory Method и расширяемость.**
   Добавление нового продукта требует нового создателя. Это
   нарушает Open/Closed Principle: код `DocumentCreator` не
   меняется, но клиентский код, выбирающий создателя, — меняется.
   В C++20-версии `makeCreator(DocType)` централизует выбор, но
   всё равно требует правки при добавлении типа.

5. **Factory Method и владение.**
   `unique_ptr<Document>` — клиент владеет продуктом. Если продукт
   нужен нескольким владельцам, используйте `shared_ptr`. В
   примере — единственный владелец.

## Где это нужно в реальной жизни

1. **Кросс-платформенные GUI-фреймворки.**
   Qt, wxWidgets, GTK используют Factory Method для создания
   виджетов: `QApplication::createWidget()` возвращает
   платформозависимый виджет (Windows, macOS, Linux). Клиент
   работает с абстрактным `QWidget`, не зная конкретный тип.

2. **Парсеры и декодеры.**
   Библиотеки для работы с форматами (PDF, DOCX, HTML) используют
   Factory Method: `DocumentCreator` создаёт нужный парсер в
   зависимости от формата. Клиент вызывает `create()` и работает с
   абстрактным `Document`.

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

6. **DI-контейнеры и фабрики.**
   DI-контейнеры (Spring, Dagger) используют Factory Method для
   создания зависимостей: `BeanFactory::getBean()` возвращает
   экземпляр нужного типа. Клиент не знает, как создаётся объект.

7. **Тестирование и моки.**
   В тестах Factory Method позволяет подменить реальный продукт на
   мок: `MockCreator::createDocument()` возвращает `MockDocument`.
   Клиентский код не меняется — он работает с абстрактным
   `DocumentCreator`.

## См. также

- [Factory Method (C++20)](../../../cpp20/factory_method/README.md) —
  тот же паттерн с `std::make_unique` и функцией
  `makeCreator(DocType)`: синтаксис проще, выбор создателя
  централизован.
- [Abstract Factory (C++11)](../../../cpp11/abstract_factory/README.md) —
  создаёт семейство продуктов; Factory Method — один продукт.
- [Builder (C++11)](../../../cpp11/builder/README.md) — пошаговое
  создание сложного объекта; Factory Method — одношаговое создание.
- [Prototype (C++11)](../../../cpp11/prototype/README.md) — копирует
  существующий объект; Factory Method — создаёт новый.
- [docs/notes.md](../../../docs/notes.md) — заметки по `cpp11/`.