# Iterator (C++20, совместимый со `std::ranges`)

Iterator в C++20 — тот же паттерн, но `Iterator` объявляет
стандартные typedef'ы (`iterator_category`, `value_type`,
`difference_type`, `pointer`, `reference`), реализует `operator==`
и post-increment `operator++(int)`. Это делает `IntRange` совместимым
со `std::ranges`: работают `std::views::transform`, `filter`,
`take` и алгоритмы STL. В C++11-версии этих typedef'ов не было, и
диапазон не работал с `std::ranges`.

## Файлы

- `iterator.hpp` — `IntRange` (хранит `begin_`, `end_`), вложенный
  `Iterator` с typedef'ами (`iterator_category =
  std::forward_iterator_tag`, `value_type = int`,
  `difference_type = std::ptrdiff_t`, `pointer = const int*`,
  `reference = int`), `operator*`, `operator++` (pre и post),
  `operator==`, `begin()`/`end()`.
- `example.cpp` — обход `IntRange(1, 4)` в `std::vector`, проверка
  `{1, 2, 3}`; затем `IntRange(1, 5) | std::views::transform(...)` —
  сумма 2+4+6+8 = 20.
- `test.cpp` — GoogleTest: `IteratesRange` (обход даёт `{1, 2, 3}`)
  и `WorksWithRanges` (`IntRange(1, 6) | std::views::filter(even)`
  даёт `{2, 4}`).

## Ключевые идеи

1. **Стандартные typedef'ы — совместимость со STL.**
   `iterator_category = std::forward_iterator_tag`,
   `value_type = int`, `difference_type = std::ptrdiff_t`,
   `pointer = const int*`, `reference = int` — эти typedef'ы
   сообщают алгоритмам STL и `std::ranges`, что `Iterator` —
   forward-итератор. Без них `std::ranges::transform` не
   компилируется.

2. **`operator==` — требование `std::ranges`.**
   `std::ranges` требует `equality_comparable`: `operator==` должен
   быть. В C++11-версии был только `operator!=`, что достаточно для
   range-based `for`, но не для `std::ranges`. В C++20-версии
   добавлен `operator==`.

3. **Post-increment `operator++(int)`.**
   `Iterator operator++(int) { auto tmp = *this; ++value_; return
   tmp; }` — возвращает копию до инкремента. Некоторые алгоритмы
   (`std::copy`, `std::ranges::copy`) используют post-increment.
   В C++11-версии его не было.

4. **`std::views::transform` и `filter`.**
   `IntRange(1, 5) | std::views::transform([](int n) { return n * 2;
   })` — ленивое преобразование. `IntRange` совместим с
   `std::ranges`, поэтому работает с адаптерами диапазонов.
   `std::views::filter` аналогично.

5. **`operator*` возвращает `int` по значению.**
   `int operator*() const { return value_; }` — для генератора
   значений это нормально: элемента в памяти нет, возвращаем
   значение. `reference = int` (не `int&`) — соответствует
   `operator*`.

## Ограничения

1. **`iterator_category = forward_iterator_tag` — не
   bidirectional.**
   `Iterator` поддерживает только `++`, не `--`. Поэтому
   `std::ranges::reverse_view` не работает. Для bidirectional нужно
   `bidirectional_iterator_tag` и `operator--`. В примере — forward
   достаточно.

2. **`operator*` возвращает по значению.**
   `reference = int`, а не `int&`. Это ограничивает использование:
   алгоритмы, которые пишут в элементы (например,
   `std::ranges::fill`), не работают. Для генератора значений это
   ожидаемо; для контейнера с элементами `operator*` должен
   возвращать ссылку.

3. **`IntRange` не владеет элементами.**
   `IntRange` генерирует значения на лету. `Iterator` хранит только
   `int value_`, не ссылку на `IntRange`. Поэтому `IntRange` можно
   уничтожить, а итератор останется валидным (но бессмысленным).
   Для контейнеров с элементами итератор обычно хранит указатель на
   контейнер или на элемент.

4. **`std::ranges` и `const`-итераторы.**
   `begin()`/`end()` — `const`, возвращают `Iterator`. Для
   `std::ranges::const_range` нужно, чтобы `Iterator` был
   `const`-итерируемым. В примере `Iterator` не имеет отдельного
   `const_iterator`, но для генератора значений это не критично.

5. **`std::ranges` и `sentinel`.**
   В C++20 можно использовать отдельный `sentinel` (тип для
   `end()`), отличный от `Iterator`. Это позволяет оптимизировать
   сравнение (например, `end()` — это `std::unreachable_sentinel`).
   В примере `end()` возвращает `Iterator`, что проще, но менее
   гибко.

## Где это нужно в реальной жизни

1. **Контейнеры и коллекции.**
   `std::vector`, `std::list`, `std::map` — все предоставляют
   итераторы. Пользовательские контейнеры (`RingBuffer`,
   `SkipList`, `BTree`) реализуют свой `Iterator` с typedef'ами для
   совместимости со STL и `std::ranges`.

2. **Ленивые диапазоны и генераторы.**
   `IntRange` — простейший генератор. В реальном коде —
   `std::views::iota`, `std::ranges::views::filter`, `transform`,
   `take`. Ленивые диапазоны позволяют обрабатывать большие потоки
   данных без материализации в памяти. `std::ranges`-совместимость
   критична для композиции адаптеров.

3. **Потоковые API и курсоры.**
   Курсоры баз данных (SQL `CURSOR`), итераторы по результатам
   запроса, потоковые чтения файлов — всё это итераторы. Клиент
   вызывает `next()`/`operator++` и получает следующий элемент, не
   загружая всё в память. `std::ranges`-совместимость позволяет
   использовать `std::ranges::copy` для потоковой обработки.

4. **Парсеры и лексеры.**
   Лексер (токенизатор) — итератор по токенам входного потока.
   Парсер вызывает `next()` и получает следующий токен. `IntRange` —
   упрощённая модель: последовательность значений без хранения.
   `std::ranges`-совместимость позволяет фильтровать токены через
   `std::views::filter`.

5. **Обход графов и деревьев.**
   Итератор по вершинам графа (BFS/DFS), итератор по узлам дерева
   (in-order, pre-order) — примеры паттерна. Клиент не знает, как
   устроен граф, только вызывает `operator++` и `operator*`.
   `std::ranges`-совместимость позволяет использовать
   `std::ranges::find_if` для поиска вершины.

6. **Сетевые протоколы и потоки.**
   Итератор по пакетам в TCP-потоке, по сообщениям в очереди
   (Kafka, RabbitMQ) — клиент читает сообщения по одному, не
   загружая весь поток. `std::ranges`-совместимость позволяет
   применять `std::views::take` для ограничения числа сообщений.

7. **Тестирование и property-based testing.**
   Генераторы значений для тестов (QuickCheck, Hypothesis) —
   итераторы по случайным или перечислимым значениям. `IntRange`
   используется для тестирования граничных случаев (пустой диапазон,
   один элемент, много элементов). `std::ranges`-совместимость
   позволяет использовать `std::ranges::equal` для сравнения
   результатов.

## См. также

- [Iterator (C++11)](../../../cpp11/iterator/README.md) — тот же
  паттерн без typedef'ов и `operator==`: работает с range-based
  `for`, но не со `std::ranges`.
- [Composite (C++20)](../../../cpp20/composite/README.md) — обход
  дерева через итератор; Composite и Iterator часто используются
  вместе.
- [Visitor (C++20)](../../../cpp20/visitor/README.md) — обход
  структуры с операцией над элементами; Iterator — только обход.
- [docs/notes.md](../../../docs/notes.md) — заметки по `cpp20/`.