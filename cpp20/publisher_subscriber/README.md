# Publisher-Subscriber (C++20, `std::unordered_map`)

Publisher-Subscriber в C++20 — тот же паттерн, но хранилище заменено
на `std::unordered_map<Token, Handler>`, а обход использует
structured bindings (`for (auto& [_, h] : handlers_)`). Вставка и
удаление — O(1) в среднем, порядок обхода не определён. Обработчик —
`std::function<void(Args...)>`, как и в C++11-версии.

## Файлы

- `publisher_subscriber.hpp` — шаблон `Publisher<Args...>` с
  `subscribe(Handler)`, `unsubscribe(Token)`, `publish(Args...)`.
  `Handler = std::function<void(Args...)>`, `Token = std::size_t`,
  хранилище — `std::unordered_map<Token, Handler>`.
- `example.cpp` — `Publisher<std::string>`: подписка, `publish("hello")`,
  проверка, что строка дошла.
- `test.cpp` — GoogleTest: `StringMessages` — подписка на
  `std::string`, `publish("hi")`, `EXPECT_EQ(got, "hi")`.

## Ключевые идеи

1. **`std::unordered_map` — O(1) в среднем.**
   `std::unordered_map<Token, Handler>` даёт O(1) на
   `subscribe()`/`unsubscribe()` и O(1) в среднем на обход. Это
   лучше `std::map` (O(log n)) для сценариев с большим числом
   подписчиков. Цена — отсутствие порядка обхода.

2. **Structured bindings.**
   `for (auto& [_, h] : handlers_) h(args...);` — C++17-синтаксис,
   читается короче, чем `pair.second`. `_` — имя для ключа, который
   не нужен.

3. **`std::function` — type erasure для обработчика.**
   `using Handler = std::function<void(Args...)>` — подписчик может
   быть лямбдой, функтором, свободной функцией. `Publisher` не знает
   конкретный тип.

4. **`Token` — идентификатор подписки.**
   `subscribe()` возвращает `Token` (`std::size_t`), который
   используется в `unsubscribe()`. Это позволяет отписаться, не
   храняя указатель на обработчик.

5. **Шаблон по аргументам.**
   `Publisher<int>` — издатель целых, `Publisher<std::string>` —
   издатель строк. Один шаблон покрывает любые сигнатуры.

## Ограничения

1. **`unordered_map` и порядок обхода.**
   Порядок вызова обработчиков не определён и может меняться при
   рехэшировании. Если порядок важен (например, приоритеты
   подписчиков), используйте `std::map` (C++11-версия) или
   сортируйте токены перед обходом.

2. **`unordered_map` и рехэширование.**
   При вставке может произойти рехэширование, которое инвалидирует
   итераторы. Если обработчик внутри `publish()` вызывает
   `subscribe()`, итерация может стать невалидной. Для сложных
   сценариев копируйте список обработчиков перед обходом.

3. **`std::function` требует копируемости.**
   `std::function` не может хранить move-only callable (например,
   лямбду, захватившую `std::unique_ptr`). В C++23 для этого есть
   `std::move_only_function`. В примере обработчики копируемы.

4. **`publish()` и исключения.**
   Если один обработчик бросает исключение, остальные не будут
   вызваны. Для устойчивости — `try`/`catch` вокруг каждого вызова
   или отдельный механизм ошибок.

5. **Владение обработчиками.**
   `Publisher` хранит `Handler` по значению (копирует). Если
   обработчик захватывает большие данные, это может быть дорого.
   Альтернатива — `std::shared_ptr<Handler>` или ссылка.

## См. также

- [Publisher-Subscriber (C++11)](../../../cpp11/publisher_subscriber/README.md) —
  тот же паттерн через `std::map`: O(log n), но с порядком обхода.
- [Observer (C++20)](../../../cpp20/observer/README.md) — похожий
  паттерн, но с явным интерфейсом `Observer` и списком указателей.
- [Strategy (C++20)](../../../cpp20/strategy/README.md) — тоже про
  `std::function`, но для смены алгоритма, а не для рассылки событий.
- [docs/notes.md](../../../docs/notes.md) — заметки по `cpp20/`.