# DIP (Dependency Inversion Principle)

DIP — принцип инверсии зависимостей: высокоуровневые модули не должны
зависеть от низкоуровневых; оба должны зависеть от абстракций.
Абстракции не должны зависеть от деталей; детали должны зависеть от
абстракций. На практике: `Service` зависит от `ILogger`, а не от
`FileLogger`; `FileLogger` реализует `ILogger`.

## Файлы

- `dip.hpp` — `bad::Service` с полем `FileLogger logger_` (жёсткая
  зависимость) и `good::Service` с `ILogger& logger_` (зависимость
  от абстракции); `ILogger`, `FileLogger`, `ConsoleLogger`.
- `test.cpp` — проверяет, что `good::Service` работает с `MockLogger`
  (инъекция зависимости) и с `FileLogger`.

## Ключевые идеи

1. **«Плохо»: жёсткая зависимость от конкретного класса.**
   `bad::Service` содержит `FileLogger logger_`. Если завтра нужен
   `ConsoleLogger`, придётся менять `Service`. `Service` зависит от
   деталей (`FileLogger`), а не от абстракции.

2. **«Хорошо»: зависимость от `ILogger`.**
   `good::Service` содержит `ILogger& logger_`. Он не знает, что
   внутри — `FileLogger` или `ConsoleLogger`. `Service` зависит от
   абстракции, а детали (`FileLogger`, `ConsoleLogger`) — от неё.

3. **Инъекция зависимости через конструктор.**
   `good::Service(ILogger& logger)` — зависимость передаётся
   снаружи, а не создаётся внутри. Это позволяет подменить логгер
   в тестах (`MockLogger`) или в runtime (`ConsoleLogger`).

4. **`MockLogger` — тест DIP.**
   `MockLogger : public ILogger` считает вызовы `log()`. Тест
   `ServiceUsesInjectedLogger` проверяет, что `Service` вызывает
   `log()` дважды. Это возможно только потому, что `Service`
   зависит от `ILogger`, а не от `FileLogger`.

5. **DIP и тестируемость.**
   Без DIP `bad::Service` жёстко привязан к `FileLogger`, и его
   нельзя протестировать без файловой системы. С DIP `good::Service`
   тестируется с `MockLogger` — без файлов, без побочных эффектов.

## Ограничения

1. **DIP не требует интерфейса для всего.**
   Если класс не имеет альтернативных реализаций и не пересекает
   границы модулей, интерфейс может быть избыточен. DIP — про
   **точки изменения** (логгер, БД, HTTP-клиент), а не про каждый
   класс.

2. **DIP и производительность.**
   Виртуальный вызов `logger_.log(...)` дороже прямого
   `logger_.log(...)` (vtable). В горячих путях это может быть
   заметно. Но обычно разница незаметна, а гибкость важнее.

3. **DIP и владение.**
   `good::Service` хранит `ILogger&` (ссылку), а не
   `std::unique_ptr<ILogger>`. Это значит, что время жизни
   логгера должно быть больше, чем у `Service`. В реальном коде
   часто используют `std::shared_ptr<ILogger>` или
   `std::unique_ptr<ILogger>` — но это уже про владение, а не
   про DIP.

## См. также

- [SRP](../srp/README.md) — Single Responsibility Principle;
  `Service` отвечает за работу, `Logger` — за логирование.
- [OCP](../ocp/README.md) — Open/Closed Principle; DIP позволяет
  добавлять новые логгеры без изменения `Service`.
- [Composition over Inheritance](../../composition_over_inheritance/README.md) —
  `Service` содержит `ILogger&`, а не наследует `FileLogger`.
- [docs/notes.md](../../../docs/notes.md) — заметки по принципам.