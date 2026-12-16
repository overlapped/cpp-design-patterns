# Visitor (C++11, классический)

Visitor — поведенческий паттерн: позволяет добавлять новые операции
к объектам, не меняя их классы. Классическая реализация использует
**двойную диспетчеризацию**: `element.accept(visitor)` вызывает
`visitor.visit(*this)`, и конкретный `visit` выбирается по
динамическому типу элемента.

## Файлы

- `visitor.hpp` — `Visitor` (абстрактный с `visit(ConcreteElementA&)`
  и `visit(ConcreteElementB&)`), `Element` (абстрактный с
  `accept(Visitor&)`), `ConcreteElementA`/`ConcreteElementB`
  (реализуют `accept` через `v.visit(*this)`).
- `test.cpp` — `Collector : public Visitor` собирает имена
  элементов; тест `DispatchesCorrectly` проверяет, что
  `accept` вызывает правильный `visit`.

## Ключевые идеи

1. **Двойная диспетчеризация.**
   `element.accept(visitor)` — первая диспетчеризация (по типу
   элемента). Внутри `accept` вызывается `v.visit(*this)` — вторая
   диспетчеризация (по типу визитора). Компилятор выбирает
   правильный `visit` по **динамическому** типу `*this`.

2. **`Element::accept` — виртуальный.**
   `virtual void accept(Visitor&) = 0` в `Element`. Каждый
   наследник реализует `accept` как `v.visit(*this)`. Это
   единственное место, где элемент знает про визитора.

3. **`Visitor::visit` — виртуальный.**
   `virtual void visit(ConcreteElementA&) = 0` и
   `virtual void visit(ConcreteElementB&) = 0`. Каждый визитор
   реализует оба `visit`. Если добавить новый элемент — придётся
   добавить новый `visit` во **все** визиторы (это цена Visitor).

4. **Новая операция — новый визитор.**
   Чтобы добавить «печать имён», пишется `NamePrinter : public
   Visitor` с `visit(A)` и `visit(B)`. Элементы (`ConcreteElementA`,
   `ConcreteElementB`) **не меняются**. Это главное преимущество
   Visitor: новые операции — без правок элементов.

5. **Цена: новый элемент — правка всех визиторов.**
   Если добавить `ConcreteElementC`, придётся добавить
   `visit(ConcreteElementC&)` в `Visitor` и во **все** реализации.
   Это обратная сторона: Visitor хорошо расширяет **операции**, но
   плохо — **типы элементов**.

## Ограничения

1. **Новый элемент ломает все визиторы.**
   `Visitor::visit(ConcreteElementC&)` — чисто виртуальный, и все
   существующие визиторы должны его реализовать. Если визиторов
   много, это большая правка.

2. **Visitor требует `accept` в каждом элементе.**
   Каждый наследник `Element` должен реализовать `accept` как
   `v.visit(*this)`. Это boilerplate, который легко забыть.

3. **Visitor и `const`.**
   В примере `visit` принимает `ConcreteElementA&` (не `const`).
   Если нужен `const`-visitor, придётся добавить
   `visit(const ConcreteElementA&)` — это удваивает количество
   `visit`-методов.

## См. также

- [Visitor (C++20)](../../../cpp20/visitor/README.md) —
  альтернатива через `std::variant` + `std::visit`: без
  `accept`, без двойной диспетчеризации, но с закрытым набором
  типов.
- [Type Erasure](../../../idioms/type_erasure/README.md) —
  динамический полиморфизм без наследования; контраст с Visitor.
- [Iterator](../../../cpp20/iterator/README.md) — тоже про обход,
  но не про операции над элементами.
- [docs/notes.md](../../../docs/notes.md) — заметки по `cpp11/`.