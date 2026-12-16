# Observer (C++11, классический GoF)

Observer — поведенческий паттерн: субъект (`Subject`) уведомляет
наблюдателей (`Observer`) об изменении состояния, не зная, кто они.
Классическая реализация — интерфейс `Observer` с виртуальным
`update(const std::string&)`, список указателей
`std::vector<Observer*>`, `attach()`/`detach()`/`notify()`.
`ConcreteSubject::setState()` меняет состояние и вызывает `notify()`,
который обходит всех наблюдателей и вызывает `update()`.

## Файлы

- `observer.hpp` — `Observer` (абстрактный с `update()`),
  `Subject` (`attach`/`detach`/`notify`, `std::vector<Observer*>`),
  `ConcreteSubject` (`setState()` вызывает `notify()`),
  `ConcreteObserver` (накапливает события в `events`).
- `example.cpp` — подключает `ConcreteObserver`, дважды вызывает
  `setState("A")`/`setState("B")`, проверяет, что событий 2.
- `test.cpp` — GoogleTest: `NotifiesAll` (оба наблюдателя получили
  событие) и `DetachStopsNotifications` (после `detach()` события не
  приходят).

## Ключевые идеи

1. **`Observer` — абстрактный интерфейс.**
   `virtual void update(const std::string& event) = 0` — контракт.
   `ConcreteObserver` реализует его, накапливая события. Субъект не
   знает конкретный тип наблюдателя.

2. **`Subject` хранит `std::vector<Observer*>`.**
   `observers_` — список указателей на наблюдателей. `attach()`
   добавляет, `detach()` удаляет через `std::remove` + `erase`
   (erase-remove idiom). `notify()` обходит список и вызывает
   `update()`.

3. **`ConcreteSubject::setState()` вызывает `notify()`.**
   `setState()` меняет `state_` и уведомляет всех наблюдателей.
   Клиент не вызывает `notify()` вручную — это ответственность
   субъекта.

4. **`ConcreteObserver` накапливает события.**
   `std::vector<std::string> events` — пример состояния наблюдателя.
   `update()` добавляет событие в вектор. В тестах проверяется размер
   `events`.

5. **Observer vs Publisher-Subscriber.**
   Observer — классический GoF с интерфейсом `Observer` и списком
   указателей. Publisher-Subscriber (`cpp11/publisher_subscriber/`) —
   вариант с `std::function` и `Token`, без интерфейса. Observer
   требует наследников; Pub-Sub — нет.

## Ограничения

1. **Observer и владение.**
   `Subject` хранит сырые указатели `Observer*` — не владеет
   наблюдателями. Наблюдатель должен пережить субъект или быть
   отписан до уничтожения. Иначе — висячий указатель. Альтернатива —
   `shared_ptr` или `weak_ptr`.

2. **Observer и `detach()` во время `notify()`.**
   Если наблюдатель вызывает `detach()` внутри `update()`, итерация
   по `observers_` может стать невалидной (инвалидация итераторов
   при удалении из `std::vector`). В примере `detach()` вызывается
   вне `notify()`. Для сложных сценариев копируйте список перед
   обходом.

3. **Observer и производительность.**
   `std::vector<Observer*>` — O(1) на `attach()`, O(n) на `detach()`
   (поиск + удаление). `notify()` — O(n). Для большого числа
   наблюдателей `detach()` может быть дорогим. Альтернатива —
   `std::list` или `std::unordered_set`.

4. **Observer и исключения.**
   Если один `update()` бросает исключение, остальные наблюдатели не
   будут уведомлены. Для устойчивости — `try`/`catch` вокруг каждого
   вызова или отдельный механизм ошибок.

5. **Observer и `const`.**
   `notify()` не `const`, потому что вызывает не-`const` `update()`.
   `Subject` не является `const`-корректным в части уведомлений. Это
   ожидаемо: уведомление меняет состояние наблюдателей.

## См. также

- [Observer (C++20)](../../../cpp20/observer/README.md) — тот же
  паттерн плюс `std::function`-подписки с `Token`: гибрид GoF и
  Pub-Sub.
- [Publisher-Subscriber (C++11)](../../../cpp11/publisher_subscriber/README.md) —
  вариант без интерфейса `Observer`, только `std::function` и
  `Token`.
- [Strategy (C++11)](../../../cpp11/strategy/README.md) — тоже про
  `std::function`, но для смены алгоритма, а не для рассылки событий.
- [docs/notes.md](../../../docs/notes.md) — заметки по `cpp11/`.