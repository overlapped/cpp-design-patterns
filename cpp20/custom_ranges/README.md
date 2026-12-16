# Custom Ranges / Views (C++20)

Custom Ranges — это свои ленивые адаптеры на базе
`std::ranges::view_interface`. Наследование от `view_interface` даёт
бесплатно `begin()`, `end()`, `size()`, `empty()`, `front()`,
`back()`, `operator bool` — если вы определили нужные методы.
Пример: view, который берёт каждый N-й элемент диапазона (stride).
Работает с любым `input_range`, ленив, не копирует данные.

## Файлы

- `custom_ranges.hpp` — `stride_view<R>` (наследник
  `std::ranges::view_interface`), итератор с `stride`, `size()` для
  `sized_range`, фабрика `stride(r, n)` и deduction guide для
  `stride_view(v, n)` (CTAD).
- `test.cpp` — проверяет базовый stride, комбинацию с
  `std::views::take` и `std::views::filter`, `size()`, пустой
  диапазон, ленивость (изменение исходного вектора видно во view)
  и deduction guide (CTAD и фабрика дают один тип).

## Ключевые идеи

1. **`view_interface` даёт бесплатно `begin`/`end`/`size`.**
   `class stride_view : public std::ranges::view_interface<stride_view<R>>`
   — CRTP, где `Derived` — сам view. Если определить `begin()` и
   `end()`, `size()`, `empty()` и т.д. появятся автоматически.

2. **Итератор хранит `current`, `end`, `stride`.**
   `operator++` прыгает на `stride` шагов. Это ленивая операция:
   данные не копируются, итератор просто движется по базовому
   диапазону.

3. **`size()` — только для `sized_range`.**
   `requires std::ranges::sized_range<R>` — если базовый диапазон
   не имеет размера, `size()` не компилируется. Это правильно: для
   `input_range` размер может быть неизвестен.

4. **Комбинация с `std::views::take` и `filter`.**
   `custom::stride(v, 2) | std::views::take(3)` работает, потому
   что `stride_view` удовлетворяет `view`. Тесты
   `StrideWithTake` и `StrideWithFilter`.

5. **Ленивость.**
   Тест `StrideIsLazy` меняет `v[0]` после создания view, и view
   видит изменение. Это доказывает, что view не копирует данные.

6. **Deduction guide для CTAD.**
   `template<std::ranges::input_range R> stride_view(R&&, std::size_t)
   -> stride_view<std::ranges::views::all_t<R>>;` позволяет писать
   `stride_view(v, 2)` без указания типа. Выводится
   `stride_view<ref_view<vector<int>>>` — view, а не копия
   контейнера. Тест `DeductionGuideWorks` проверяет, что CTAD и
   фабрика дают один и тот же тип.

## Ограничения

1. **`_RangeAdaptorClosure` — внутренний тип libstdc++.**
   В упрощённой версии используется `custom::stride(r, n)`. Если
   хотите `|`, можно определить свой adaptor closure через
   `std::ranges::range_adaptor_closure` (C++23) — но это отдельная
   тема.

2. **`iterator_concept = std::input_iterator_tag`.**
   Stride view одноразовый (как `input_range`). Если нужен
   `forward_range`, итератор должен быть копируемым и поддерживать
   multi-pass — это сложнее.

3. **`size()` может быть неточным для `input_range`.**
   Для `input_range` размер неизвестен, и `size()` не компилируется.
   Для `forward_range` можно посчитать, но это O(N) — лучше
   использовать `std::ranges::distance`.

4. **Два способа создать view.**
   `stride(v, n)` (фабрика) и `stride_view(v, n)` (CTAD) дают
   один и тот же тип. В реальном коде достаточно одного способа;
   в образовательном репозитории показаны оба, чтобы читатель
   увидел разницу между фабрикой и deduction guide.

## См. также

- [Generator](../../cpp23/generator/README.md) — `std::generator` на
  корутинах; тоже ленивые последовательности, но через `co_yield`,
  а не через итераторы.
- [Expression Templates](../../cpp23/expression_templates/README.md) —
  ленивые вычисления над векторами; контраст: ET строит дерево
  выражений, а ranges — итераторы.
- [Iterator](../../cpp20/iterator/README.md) — классический паттерн
  Iterator; ranges — его современная замена.
- [docs/notes.md](../../docs/notes.md) — заметки по `cpp20/`.