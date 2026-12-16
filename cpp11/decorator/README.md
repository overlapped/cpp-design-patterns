# Decorator (C++11, классический)

Decorator — структурный паттерн: динамически добавляет объекту новые
обязанности, не меняя его класс. В примере — **кофейный декоратор**:
базовый `Coffee` (`Espresso`), абстрактный `CoffeeDecorator`,
который владеет `std::unique_ptr<Coffee> inner_` и делегирует ему
вызовы, и конкретные декораторы `Milk`/`Sugar`, которые добавляют к
`description()` и `cost()` своё. Декораторы можно стакать: `Sugar(Milk(Espresso()))`
даёт `"Espresso + Milk + Sugar"` и стоимость `2 + 1 + 1 = 4`.
В C++11-версии создание — `std::unique_ptr<Coffee>(new ...)`.

## Файлы

- `decorator.hpp` — `Coffee` (абстрактный с `description()` и
  `cost()`), `Espresso` (базовый напиток), `CoffeeDecorator`
  (абстрактный, хранит `unique_ptr<Coffee> inner_`), `Milk`/`Sugar`
  (конкретные декораторы, добавляют `" + Milk"`/`" + Sugar"` и `+1`
  к стоимости).
- `example.cpp` — `Sugar(Milk(Espresso()))`, проверяет
  `c->cost() == 4`.
- `test.cpp` — GoogleTest: `StacksDecorators` — проверяет
  `cost() == 4` и `description() == "Espresso + Milk + Sugar"`.

## Ключевые идеи

1. **Декоратор реализует тот же интерфейс.**
   `CoffeeDecorator : public Coffee` — декоратор является `Coffee`.
   Клиент работает с `unique_ptr<Coffee>` и не знает, базовый это
   напиток или обёрнутый. Подмена прозрачна.

2. **Композиция, а не наследование.**
   `CoffeeDecorator` хранит `unique_ptr<Coffee> inner_` — владеет
   обёрнутым объектом. `Milk::description()` вызывает
   `inner_->description()` и добавляет `" + Milk"`. Это
   композиция: декоратор **содержит** другой `Coffee`, а не
   наследует от `Espresso`. Наследование потребовало бы класса на
   каждую комбинацию (MilkEspresso, SugarMilkEspresso, ...) —
   взрыв числа классов.

3. **Стакование декораторов.**
   `Sugar(Milk(Espresso()))` — `Sugar` оборачивает `Milk`, который
   оборачивает `Espresso`. Вызов `description()` идёт по цепочке:
   `Sugar` → `Milk` → `Espresso`. Каждый добавляет свою часть.
   Порядок важен: `Milk(Sugar(Espresso()))` даст
   `"Espresso + Sugar + Milk"`.

4. **`unique_ptr<Coffee>` — владение.**
   `CoffeeDecorator` владеет `inner_`. При уничтожении декоратора
   уничтожается и обёрнутый объект. Цепочка владения:
   `Sugar` → `Milk` → `Espresso`. Никаких утечек.

5. **`using CoffeeDecorator::CoffeeDecorator;` — наследование
   конструктора.**
   `Milk` и `Sugar` не пишут свой конструктор — они наследуют
   `explicit CoffeeDecorator(std::unique_ptr<Coffee> c)`. Это
   C++11-возможность (inheriting constructors). Без неё пришлось бы
   писать `explicit Milk(std::unique_ptr<Coffee> c) :
   CoffeeDecorator(std::move(c)) {}` в каждом декораторе.

## Ограничения

1. **Decorator и `new` в C++11.**
   `std::unique_ptr<Coffee>(new Milk(std::unique_ptr<Coffee>(new
   Espresso())))` — длинно и читается тяжело. В C++20-версии —
   `std::make_unique<Milk>(std::make_unique<Espresso>())`, короче и
   безопаснее. Это единственное синтаксическое отличие.

2. **Decorator и порядок.**
   Порядок декораторов влияет на результат: `Milk(Sugar(Espresso()))`
   даёт `"Espresso + Sugar + Milk"`, а `Sugar(Milk(Espresso()))` —
   `"Espresso + Milk + Sugar"`. Клиент должен помнить порядок. В
   примере порядок фиксирован, но в общем случае это источник
   ошибок.

3. **Decorator и производительность.**
   Каждый декоратор добавляет виртуальный вызов. Цепочка из N
   декораторов — N виртуальных вызовов на `description()`/`cost()`.
   Для глубоких цепочек это может быть заметно. Альтернатива —
   шаблонный декоратор (static polymorphism) или битовые флаги.

4. **Decorator и владение.**
   `unique_ptr<Coffee>` — декоратор владеет обёрнутым объектом.
   Если обёрнутый объект нужен кому-то ещё, используйте
   `shared_ptr`. В примере — единственный владелец.

5. **Decorator и `const`.**
   `description()` и `cost()` — `const`, потому что не меняют
   объект. `inner_->description()` вызывается на
   `unique_ptr<Coffee>` внутри `const`-метода — это допустимо,
   потому что `unique_ptr::operator->` возвращает `Coffee*`, а
   `Coffee::description()` — `const`. Если бы `description()` была
   не-`const`, вызов не скомпилировался бы.

## Где это нужно в реальной жизни

1. **Потоки ввода-вывода (Java I/O, C++ streams).**
   `std::ifstream` + `std::istream_iterator` + `std::back_inserter` —
   декораторы над потоком. Java `BufferedReader(new
   FileReader("file"))` — классический пример: `BufferedReader`
   добавляет буферизацию к `FileReader`. Каждый декоратор добавляет
   обязанность.

2. **GUI и виджеты.**
   В Qt/WinForms декораторы добавляют к виджету рамку, скроллбар,
   тень: `ScrollDecorator(TextView)`, `BorderDecorator(TextView)`.
   Виджет не меняет класс — декоратор добавляет поведение.

3. **HTTP-клиенты и middleware.**
   Middleware в Express.js/Koa — декораторы над обработчиком
   запроса: логирование, аутентификация, сжатие, кэширование.
   Каждый middleware оборачивает следующий и добавляет поведение.
   `Sugar(Milk(Espresso()))` — модель цепочки middleware.

4. **Кофейни и заказы.**
   Прямая модель: `Espresso` + `Milk` + `Sugar` + `WhippedCream`.
   Каждый декоратор добавляет к описанию и стоимости. Это
   буквально пример из GoF.

5. **Сжатие и шифрование потоков.**
   `GZIPOutputStream(new FileOutputStream("file"))` — декоратор
   сжатия над потоком. `CipherOutputStream` — декоратор шифрования.
   Цепочка: файл → шифрование → сжатие → сеть.

6. **Логирование и метрики.**
   Декоратор над сервисом: `LoggingDecorator(Service)`,
   `MetricsDecorator(Service)`, `RetryDecorator(Service)`. Каждый
   добавляет поведение (логи, метрики, повтор) к базовому сервису,
   не меняя его класс.

7. **Тестирование и моки.**
   В тестах декоратор позволяет добавить к моку поведение
   (например, `CountingDecorator(MockService)` считает вызовы).
   Клиент работает с `Service`, не зная о декораторе.

## См. также

- [Decorator (C++20)](../../../cpp20/decorator/README.md) — тот же
  паттерн с `std::make_unique`: синтаксис проще, семантика та же.
- [Proxy (C++11)](../../../cpp11/proxy/README.md) — тоже
  оборачивает объект, но контролирует доступ, а не добавляет
  поведение.
- [Adapter (C++11)](../../../cpp11/adapter/README.md) — меняет
  интерфейс, а не добавляет поведение.
- [Composite (C++11)](../../../cpp11/composite/README.md) — тоже
  про композицию объектов, но для древовидных структур.
- [docs/notes.md](../../../docs/notes.md) — заметки по `cpp11/`.