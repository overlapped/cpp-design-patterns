# OCP (Open/Closed Principle)

OCP — принцип открытости/закрытости: классы должны быть **открыты
для расширения**, но **закрыты для изменения**. Новая фигура —
новый класс, а не правка `switch`/`enum` в существующей функции.
`good::totalArea` не меняется при добавлении `Triangle`: он
работает с любым наследником `Shape`.

## Файлы

- `ocp.hpp` — `bad::Shape` с `enum ShapeType` и `bad::area` со
  `switch` (новая фигура требует правки `area` и `enum`);
  `good::Shape` с `area()`, `good::Circle`, `good::Square`,
  `good::totalArea` (работает с любым наследником).
- `test.cpp` — проверяет площадь круга в обеих версиях и расширение
  новым классом `Triangle` без правок `good::totalArea`.

## Ключевые идеи

1. **«Плохо»: новая фигура — правка `switch` и `enum`.**
   `bad::area` содержит `switch (s.type)`. Чтобы добавить
   `Triangle`, нужно добавить `ShapeType::Triangle` в `enum` и
   `case` в `switch`. Это нарушение OCP: `area` **изменяется** при
   расширении.

2. **«Хорошо»: новая фигура — новый класс.**
   `good::Triangle : public Shape` с `area()`. `good::totalArea`
   не меняется: он вызывает `s->area()` через виртуальную функцию.
   Это OCP в действии: `totalArea` **закрыт** для изменения,
   `Shape` **открыт** для расширения.

3. **`totalArea` не знает про конкретные фигуры.**
   `good::totalArea` работает с `std::vector<std::unique_ptr<Shape>>`.
   Он не знает, что внутри — `Circle`, `Square` или `Triangle`.
   Это позволяет добавлять новые фигуры без правок `totalArea`.

4. **Тест `ExtendWithNewShape` — проверка OCP.**
   Определяет `Triangle` локально в тесте, кладёт в
   `std::vector<std::unique_ptr<good::Shape>>` и проверяет
   `good::totalArea(v) == 6.0`. `totalArea` не менялся — это
   доказывает, что OCP соблюдён.

5. **OCP и виртуальные функции.**
   `good::Shape::area()` — `virtual`. `totalArea` вызывает её через
   указатель. Это динамическая диспетчеризация, которая позволяет
   OCP работать. В C++20 можно использовать `std::variant` +
   `std::visit` — но это другая тема.

## Ограничения

1. **OCP не означает «никогда не меняй код».**
   Если меняется **контракт** (`Shape::area` теперь принимает
   параметр), придётся менять всех наследников. OCP — про
   **расширение** (новая фигура), а не про **изменение контракта**.

2. **OCP и производительность.**
   Виртуальный вызов `s->area()` дороже `switch`. В горячих путях
   это может быть заметно. Но обычно разница незаметна, а
   расширяемость важнее.

3. **OCP и «преждевременная абстракция».**
   Если фигур всего две и они не будут меняться, `switch` может
   быть проще. OCP оправдан, когда расширение **ожидается** (новые
   фигуры, новые типы). Это баланс с KISS/YAGNI.

## См. также

- [SRP](../srp/README.md) — Single Responsibility Principle;
  `Shape` отвечает за площадь, `totalArea` — за сумму.
- [LSP](../lsp/README.md) — Liskov Substitution Principle; `Circle`,
  `Square`, `Triangle` должны соблюдать контракт `Shape::area()`.
- [DIP](../dip/README.md) — Dependency Inversion Principle;
  `totalArea` зависит от `Shape`, а не от конкретных фигур.
- [Strategy](../../../cpp20/strategy/README.md) — альтернатива
  наследованию для OCP: поведение передаётся через `std::function`.
- [docs/notes.md](../../../docs/notes.md) — заметки по принципам.