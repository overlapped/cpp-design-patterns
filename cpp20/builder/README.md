# Builder (C++20, fluent builder)

Builder в C++20 — **fluent builder**: `PizzaBuilder` не абстрактный,
а конкретный класс с цепочкой методов `dough()`, `sauce()`,
`topping()`, каждый возвращает `PizzaBuilder&` для продолжения
цепочки. `build()` возвращает `Pizza`. Директор (`Waiter`) не нужен
— клиент сам вызывает шаги в нужном порядке. Шаги опциональны:
можно не вызывать `sauce()`, и поле останется пустым (значение по
умолчанию). В примере —
`PizzaBuilder{}.dough("thin").sauce("tomato").topping("mozzarella").build()`.

## Файлы

- `builder.hpp` — `Pizza` (`dough`, `sauce`, `topping`),
  `PizzaBuilder` (`dough(std::string)`, `sauce(std::string)`,
  `topping(std::string)` возвращают `PizzaBuilder&`, `build() const`
  возвращает `Pizza`, приватные поля `dough_`, `sauce_`, `topping_`).
- `example.cpp` — `PizzaBuilder{}.dough("thin").sauce("tomato").topping("mozzarella").build()`,
  проверяет `p.topping == "mozzarella"`.
- `test.cpp` — GoogleTest: `FluentBuild` (все три шага, проверяет
  `dough`, `sauce`, `topping`) и `PartialBuildUsesDefaults` (только
  `dough("thin")`, `sauce` пустой).

## Ключевые идеи

1. **Fluent-интерфейс — цепочка вызовов.**
   `PizzaBuilder& dough(std::string d) { dough_ = std::move(d);
   return *this; }` — каждый метод возвращает `*this`, что позволяет
   вызывать методы цепочкой:
   `PizzaBuilder{}.dough("thin").sauce("tomato").topping("mozzarella").build()`.
   Это читается как предложение на английском.

2. **`std::move` в сеттерах.**
   `dough_ = std::move(d)` — перемещение строки, а не копирование.
   Аргумент `std::string d` принимается по значению (перемещение из
   временного объекта или копия из lvalue), затем перемещается в
   поле. Это избегает лишней копии.

3. **`build() const` — возврат продукта.**
   `Pizza build() const { return {dough_, sauce_, topping_}; }` —
   возвращает `Pizza` по значению (копирует строки). `build()` —
   `const`, потому что не меняет строителя. После `build()` строитель
   можно использовать снова (он не сбрасывается).

4. **Шаги опциональны.**
   В отличие от классического Builder, где `build()` вызывает все
   `make*()`, fluent builder позволяет пропустить шаг. Если
   `sauce()` не вызван, `sauce_` остаётся пустым (значение по
   умолчанию `std::string`). Это гибче: клиент вызывает только
   нужные шаги.

5. **Директор не нужен.**
   В классическом Builder `Waiter` управляет порядком шагов. В
   fluent builder клиент сам вызывает шаги в нужном порядке. Это
   проще: нет отдельного класса-директора, нет виртуальных
   `make*()`. Но клиент должен знать порядок шагов (если он важен).

## Ограничения

1. **Fluent builder и порядок шагов.**
   Клиент сам вызывает шаги в нужном порядке. Если порядок важен
   (например, `sauce()` должен быть до `topping()`), fluent builder
   не гарантирует его. Альтернатива — классический Builder с
   директором (`Waiter`), который фиксирует порядок.

2. **Fluent builder и обязательные шаги.**
   Fluent builder не требует вызывать все шаги. Если какой-то шаг
   обязателен, нужно проверять его в `build()` (например,
   `assert(!dough_.empty())`) или использовать отдельный тип для
   каждого этапа (type-state builder). В примере — шаги
   опциональны, `build()` не проверяет.

3. **Fluent builder и производительность.**
   Каждый сеттер — обычный вызов (не виртуальный), инлайнится.
   `build()` копирует строки — O(n) по длине строк. Для коротких
   строк SSO делает копию дешёвой. Для длинных — можно использовать
   `std::move` в `build()`, но тогда `build()` не будет `const`.

4. **Fluent builder и `const`.**
   Сеттеры не `const`, потому что меняют поля. `build()` — `const`,
   потому что не меняет строителя. Если `build()` вызывается
   несколько раз, каждый раз возвращается новая `Pizza` (копия
   полей). Это ожидаемо: строитель не сбрасывается.

5. **Fluent builder и наследование.**
   Если нужно расширить `PizzaBuilder` (например,
   `StuffedCrustBuilder`), fluent-интерфейс усложняется: методы
   базового класса возвращают `PizzaBuilder&`, а не
   `StuffedCrustBuilder&`. Для продолжения цепочки после методов
   базового класса нужно приведение типа. Альтернатива — CRTP или
   классический Builder с наследованием.

## Где это нужно в реальной жизни

1. **Сложные объекты с множеством параметров.**
   `Pizza` с десятками параметров (тесто, соус, начинка, размер,
   добавки) — классический пример. Fluent builder позволяет строить
   объект пошагово, не передавая все параметры в конструктор. В
   реальном коде — `HttpRequestBuilder`, `SqlQueryBuilder`,
   `CarBuilder`.

2. **SQL-запросы.**
   `QueryBuilder` — fluent builder:
   `SELECT("id").FROM("users").WHERE("age > 18").ORDER_BY("name").build()`.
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

- [Builder (C++11)](../../../cpp11/builder/README.md) — тот же
  паттерн, но классический GoF: абстрактный `PizzaBuilder` с
  виртуальными `make*()`, директор `Waiter`, сырой указатель.
- [Factory Method (C++20)](../../../cpp20/factory_method/README.md) —
  создаёт объект за один шаг; Builder — пошагово.
- [Abstract Factory (C++20)](../../../cpp20/abstract_factory/README.md) —
  создаёт семейство продуктов; Builder — один сложный объект.
- [Prototype (C++20)](../../../cpp20/prototype/README.md) — копирует
  существующий объект; Builder — создаёт новый.
- [docs/notes.md](../../../docs/notes.md) — заметки по `cpp20/`.