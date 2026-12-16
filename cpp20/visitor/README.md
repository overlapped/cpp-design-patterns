# Visitor (C++20, std::variant + std::visit)

Visitor в C++20 можно реализовать через `std::variant` +
`std::visit`. Вместо `accept`/`visit` с двойной диспетчеризацией —
закрытый набор типов (`std::variant<A, B>`) и визитор как callable
с `operator()` для каждого типа. Компилятор сам выбирает нужный
`operator()` по активному типу варианта.

## Файлы

- `visitor.hpp` — `ConcreteElementA`/`ConcreteElementB` (простые
  структуры), `Element = std::variant<...>`, `ConcreteVisitor` с
  `operator()` для каждого типа, `applyVisitor(e, v)` — обёртка
  над `std::visit`.
- `test.cpp` — `Collect` с `operator()` для `A` и `B`; тест
  `VariantVisit` проверяет, что `std::visit` вызывает правильный
  `operator()`.

## Ключевые идеи

1. **`std::variant` — закрытый набор типов.**
   `using Element = std::variant<ConcreteElementA, ConcreteElementB>`.
   Все возможные типы известны на этапе компиляции. Добавить новый
   тип — значит добавить его в `variant` (и перекомпилировать всех,
   кто использует `Element`).

2. **`std::visit` — диспетчеризация по активному типу.**
   `std::visit(visitor, element)` вызывает `visitor.operator()` для
   того типа, который сейчас хранится в `element`. Компилятор
   генерирует `switch` по индексу варианта — это быстрее, чем
   виртуальные вызовы.

3. **Визитор — callable с `operator()` для каждого типа.**
   `struct Collect { void operator()(const A&); void
   operator()(const B&); }`. Не нужно наследовать `Visitor` —
   достаточно, чтобы у callable были нужные `operator()`.

4. **`applyVisitor` — обёртка.**
   `applyVisitor(e, v)` вызывает `std::visit(v, e)`. Это
   синтаксический сахар: можно вызывать `std::visit` напрямую,
   но обёртка делает код читаемее.

5. **Нет `accept` — нет двойной диспетчеризации.**
   В классическом Visitor `element.accept(visitor)` вызывает
   `visitor.visit(*this)`. Здесь — сразу `std::visit(visitor,
   element)`. Компилятор знает все типы варианта и генерирует
   `switch`, без виртуальных вызовов.

## Ограничения

1. **Закрытый набор типов.**
   `std::variant` требует, чтобы все типы были известны на этапе
   компиляции. Добавить новый тип в runtime нельзя. В классическом
   Visitor можно добавить наследника `Element` без перекомпиляции
   `variant` — но придётся править все визиторы.

2. **Визитор должен обрабатывать все типы.**
   Если у callable нет `operator()` для какого-то типа из
   `variant`, `std::visit` не скомпилируется. Это хорошо: нельзя
   забыть обработать случай. Но это значит, что при добавлении
   нового типа в `variant` придётся обновить все визиторы.

3. **`std::visit` и производительность.**
   `std::visit` генерирует `switch` по индексу варианта. Это
   быстрее виртуальных вызовов, но медленнее, чем прямой вызов
   известного типа. Для горячих путей иногда лучше
   `std::get_if` + `if`.

## См. также

- [Visitor (C++11)](../../../cpp11/visitor/README.md) —
  классическая реализация через `accept`/`visit` с двойной
  диспетчеризацией.
- [Type Erasure](../../../idioms/type_erasure/README.md) —
  динамический полиморфизм без наследования; контраст с
  `std::variant`.
- [CRTP](../../../cpp20/crtp/README.md) — статический полиморфизм;
  контраст с динамическим `std::visit`.
- [docs/notes.md](../../../docs/notes.md) — заметки по `cpp20/`.