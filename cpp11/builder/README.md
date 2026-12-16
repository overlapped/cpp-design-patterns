# Builder (C++11, классический GoF)

Builder — порождающий паттерн: позволяет пошагово создавать сложный
объект, отделяя процесс конструирования от его представления. В
примере — **пицца**: `Pizza` — продукт с полями `dough`, `sauce`,
`topping`; `PizzaBuilder` — абстрактный строитель с шаблонным
методом `build()`, который вызывает виртуальные `makeDough()`,
`makeSauce()`, `makeTopping()`; `MargheritaBuilder` и
`PepperoniBuilder` — конкретные строители; `Waiter` — **директор**
(director), который управляет порядком шагов: `construct()` вызывает
`builder_->build()` и возвращает `builder_->get()`. В C++11-версии
`Waiter` хранит **сырой указатель** `PizzaBuilder* builder_` — не
владеет строителем.

## Файлы

- `builder.hpp` — `Pizza` (`dough`, `sauce`, `topping`, `describe()`
  через `std::ostringstream`), `PizzaBuilder` (`build()` вызывает
  `makeDough()`/`makeSauce()`/`makeTopping()`, `get()` возвращает
  `Pizza`, приватные поля `dough_`, `sauce_`, `topping_`),
  `MargheritaBuilder`/`PepperoniBuilder` (реализации `make*()`),
  `Waiter` (`construct()` вызывает `builder_->build()` и
  `builder_->get()`, хранит `PizzaBuilder* builder_`).
- `example.cpp` — `MargheritaBuilder m; Waiter w(&m); auto p =
  w.construct();` — печатает `describe()`, проверяет
  `p.topping == "mozzarella"`.
- `test.cpp` — GoogleTest: `Margherita` (`dough == "thin"`,
  `topping == "mozzarella"`) и `Pepperoni` (`dough == "thick"`,
  `topping == "pepperoni"`).

## Ключевые идеи

1. **`PizzaBuilder::build()` — шаблонный метод.**
   `build()` — не виртуальный, вызывает виртуальные `makeDough()`,
   `makeSauce()`, `makeTopping()` в фиксированном порядке. Это
   позволяет добавить общую логику (валидацию, логирование) в
   `build()`, не дублируя её в каждом строителе. Конкретные
   строители реализуют только `make*()`.

2. **`Waiter` — директор (director).**
   `Waiter` управляет порядком шагов: `construct()` вызывает
   `builder_->build()` и возвращает `builder_->get()`. Клиент не
   знает, как именно строится пицца, — он вызывает `construct()`.
   Директор отделяет клиента от строителя.

3. **`PizzaBuilder` хранит промежуточное состояние.**
   `dough_`, `sauce_`, `topping_` — приватные поля строителя.
   `make*()` заполняют их, `get()` возвращает `Pizza` с этими
   значениями. Строитель накапливает состояние по шагам.

4. **Сырой указатель — не владение.**
   `Waiter` хранит `PizzaBuilder* builder_` — сырой указатель, не
   владеет строителем. Клиент создаёт строителя (`MargheritaBuilder
   m`) и передаёт его в `Waiter(&m)`. Строитель живёт дольше
   `Waiter`. Это простейший вариант, но требует дисциплины.

5. **Builder vs Factory Method.**
   Factory Method создаёт объект **за один шаг** (`create()`).
   Builder создаёт объект **пошагово** (`dough()`, `sauce()`,
   `topping()`). Builder полезен, когда объект сложный и имеет много
   параметров. В C++20-версии — fluent builder с цепочкой вызовов
   (`PizzaBuilder{}.dough("thin").sauce("tomato").build()`).

## Ограничения

1. **Builder и владение (сырой указатель).**
   `Waiter` хранит `PizzaBuilder* builder_` — не владеет. Если
   строитель уничтожен раньше `Waiter`, — висячий указатель. Клиент
   должен гарантировать время жизни. Альтернатива —
   `std::unique_ptr<PizzaBuilder>` (но тогда `Waiter` владеет
   строителем) или ссылка.

2. **Builder и обязательные шаги.**
   `PizzaBuilder::build()` вызывает все три `make*()`. Если
   какой-то шаг необязателен, `build()` должен его пропускать или
   `make*()` должен возвращать значение по умолчанию. В примере все
   шаги обязательны. В C++20-версии — fluent builder, где шаги
   опциональны (можно не вызывать `sauce()`).

3. **Builder и `get()` — копирование.**
   `Pizza get() const { return {dough_, sauce_, topping_}; }` —
   возвращает `Pizza` по значению (копирует строки). Для больших
   объектов это может быть дорого. Альтернатива — `std::move` или
   возврат `unique_ptr<Pizza>`. В примере — строки короткие, SSO
   делает копию дешёвой.

4. **Builder и производительность.**
   `build()` вызывает три виртуальных `make*()` — O(1), но с
   накладными расходами на vtable. `Waiter::construct()` добавляет
   ещё один виртуальный вызов (`builder_->build()`). В горячих
   путях это может быть заметно. Альтернатива — шаблонный builder
   (static polymorphism) или fluent builder.

5. **Builder и `const`.**
   `build()` не `const`, потому что меняет `dough_`, `sauce_`,
   `topping_`. `get()` — `const`, потому что не меняет строителя.
   `Waiter::construct()` не `const`, потому что вызывает
   `builder_->build()` (не-`const`). Это ожидаемо: строительство
   меняет состояние.

## Где это нужно в реальной жизни

1. **Сложные объекты с множеством параметров.**
   `Pizza` с десятками параметров (тесто, соус, начинка, размер,
   добавки) — классический пример. Builder позволяет строить объект
   пошагово, не передавая все параметры в конструктор. В реальном
   коде — `HttpRequestBuilder`, `SqlQueryBuilder`, `CarBuilder`.

2. **SQL-запросы.**
   `QueryBuilder` — fluent builder: `SELECT("id").FROM("users").WHERE("age > 18").ORDER_BY("name").build()`.
   Клиент строит запрос пошагово. ORM (Hibernate, SQLAlchemy)
   используют Builder для генерации SQL.

3. **HTTP-запросы.**
   `HttpRequestBuilder` — `GET("/api").header("Authorization",
   "Bearer ...").body(...).build()`. Клиент строит запрос пошагово.
   Retrofit, OkHttp используют Builder.

4. **Конфигурации и настройки.**
   `ConfigBuilder` — `host("localhost").port(8080).timeout(30).build()`.
   Клиент строит конфигурацию пошагово. Spring Boot, .NET
   Configuration используют Builder.

5. **Документы и отчёты.**
   `ReportBuilder` — `title("Sales").section("Q1").table(...).build()`.
   Клиент строит отчёт пошагово. JasperReports, Crystal Reports
   используют Builder.

6. **Игровые персонажи и уровни.**
   `CharacterBuilder` — `name("Hero").health(100).strength(10).build()`.
   Клиент строит персонажа пошагово. В играх Builder используется
   для создания уровней, врагов, предметов.

7. **Тестирование и фикстуры.**
   В тестах Builder позволяет строить объекты с нужными полями:
   `UserBuilder{}.name("Alice").age(30).build()`. Тест не
   перечисляет все параметры конструктора — только нужные. Это
   упрощает тесты и делает их читаемыми.

## См. также

- [Builder (C++20)](../../../cpp20/builder/README.md) — тот же
  паттерн, но через fluent builder с цепочкой вызовов: шаги
  опциональны, синтаксис проще, директор не нужен.
- [Factory Method (C++11)](../../../cpp11/factory_method/README.md) —
  создаёт объект за один шаг; Builder — пошагово.
- [Abstract Factory (C++11)](../../../cpp11/abstract_factory/README.md) —
  создаёт семейство продуктов; Builder — один сложный объект.
- [Prototype (C++11)](../../../cpp11/prototype/README.md) — копирует
  существующий объект; Builder — создаёт новый.
- [docs/notes.md](../../../docs/notes.md) — заметки по `cpp11/`.