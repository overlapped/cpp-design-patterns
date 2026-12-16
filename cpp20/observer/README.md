# Observer (C++20, GoF + `std::function`-подписки)

Observer в C++20 — гибрид классического GoF и Publisher-Subscriber:
`Subject` поддерживает и старых наблюдателей через интерфейс
`Observer` (`attach`/`detach`), и новые подписки через
`std::function` с `Token` (`subscribe`/`unsubscribe`). `notify()`
обходит оба списка. Это позволяет постепенно мигрировать с
классического Observer на callable-подписки, не ломая существующий
код.

## Файлы

- `observer.hpp` — `Observer` (абстрактный с `update()`),
  `Subject` (`attach`/`detach` для `Observer*`,
  `subscribe`/`unsubscribe` для `std::function` с `Token`,
  `notify()` обходит оба списка), `ConcreteSubject` (`setState()`
  вызывает `notify()`), `ConcreteObserver`.
- `example.cpp` — подключает и `ConcreteObserver`, и лямбду; после
  `setState("A")` оба получили событие; после `unsubscribe(t)` и
  `setState("B")` лямбда не вызывается, а наблюдатель — вызывается.
- `test.cpp` — GoogleTest: `GoFAndCallback` (оба механизма работают
  одновременно) и `Unsubscribe` (после отписки лямбда не вызывается).

## Ключевые идеи

1. **Два механизма подписки.**
   `attach(Observer*)`/`detach(Observer*)` — классический GoF.
   `subscribe(Callback)`/`unsubscribe(Token)` — callable-подписки.
   `notify()` обходит `observers_` (указатели) и `callbacks_`
   (пары `Token` + `std::function`). Оба механизма сосуществуют.

2. **`std::function` — type erasure для callback.**
   `using Callback = std::function<void(const std::string&)>` —
   подписчик может быть лямбдой, функтором, свободной функцией.
   `Subject` не знает конкретный тип.

3. **`Token` — идентификатор подписки.**
   `subscribe()` возвращает `Token` (`std::size_t`), который
   используется в `unsubscribe()`. Это позволяет отписаться, не
   храняя указатель на callback.

4. **`std::vector<std::pair<Token, Callback>>` — хранилище
   callbacks.**
   `callbacks_` — вектор пар. `unsubscribe()` удаляет через
   `std::remove_if` + `erase` (erase-remove idiom). Поиск по токену —
   O(n), но для небольшого числа подписчиков это приемлемо.

5. **Structured bindings в `notify()`.**
   `for (auto& [_, cb] : callbacks_) cb(event);` — C++17-синтаксис,
   читается короче, чем `pair.second`. `_` — имя для токена, который
   не нужен.

## Ограничения

1. **Observer и владение.**
   `Subject` хранит сырые указатели `Observer*` — не владеет
   наблюдателями. Наблюдатель должен пережить субъект или быть
   отписан до уничтожения. Иначе — висячий указатель. Для callbacks
   владение — по значению (копируются в `std::function`).

2. **Observer и `detach()`/`unsubscribe()` во время `notify()`.**
   Если наблюдатель вызывает `detach()` или `unsubscribe()` внутри
   `update()`/callback, итерация по `observers_`/`callbacks_` может
   стать невалидной (инвалидация итераторов при удалении из
   `std::vector`). В примере отписка вызывается вне `notify()`. Для
   сложных сценариев копируйте список перед обходом.

3. **Observer и производительность.**
   `notify()` обходит два вектора — O(n + m), где n — число
   наблюдателей, m — число callbacks. `unsubscribe()` — O(m) на
   поиск + удаление. Для большого числа подписчиков `std::vector`
   может быть медленным; альтернатива — `std::unordered_map<Token,
   Callback>` (O(1) в среднем).

4. **Observer и исключения.**
   Если один `update()` или callback бросает исключение, остальные
   не будут уведомлены. Для устойчивости — `try`/`catch` вокруг
   каждого вызова или отдельный механизм ошибок.

5. **Observer и `const`.**
   `notify()` не `const`, потому что вызывает не-`const` `update()` и
   callback. `Subject` не является `const`-корректным в части
   уведомлений. Это ожидаемо: уведомление меняет состояние
   наблюдателей.

## См. также

- [Observer (C++11)](../../../cpp11/observer/README.md) — классический
  GoF без callable-подписок: только `Observer*` и `attach`/`detach`.
- [Publisher-Subscriber (C++20)](../../../cpp20/publisher_subscriber/README.md) —
  только callable-подписки через `std::unordered_map` и `Token`, без
  интерфейса `Observer`.
- [Strategy (C++20)](../../../cpp20/strategy/README.md) — тоже про
  `std::function`, но для смены алгоритма, а не для рассылки событий.
- [docs/notes.md](../../../docs/notes.md) — заметки по `cpp20/`.