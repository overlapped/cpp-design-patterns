# std::formatter (C++20/23)

`std::formatter<T>` — специализация шаблона для пользовательских
типов. Позволяет использовать `std::format` и `std::print` с вашими
типами, поддерживая format specifiers (выравнивание, ширина,
точность). В отличие от `operator<<`, `formatter` не требует
включать `<ostream>` в заголовок и работает с `std::print` (C++23).

## Файлы

- `formatter.hpp` — три специализации: `Point` (две координаты,
  поддерживает `{:.Nf}`), `Color` (enum, выводит имя), `User`
  (struct с `name` и `age`).
- `test.cpp` — проверяет базовый формат `Point`, precision, `Color`,
  `User`, несколько аргументов и `std::format_to`.

## Ключевые идеи

1. **`std::formatter<T>` — специализация шаблона.**
   Для каждого типа пишется `template<> struct std::formatter<Point>
   { ... }`. Компилятор подхватывает её, когда встречает
   `std::format("{}", point)`.

2. **`parse()` — разбор format spec.**
   `std::format("{:.2f}", p)` передаёт в `parse()` строку `".2f"`.
   Вы решаете, какие spec поддерживать. В примере — только `.Nf`
   (precision), остальное игнорируется.

3. **`format()` — запись в output iterator.**
   `std::format_to(ctx.out(), "...", args...)` возвращает итератор
   на конец записанного. Это позволяет вкладывать formatter'ы.

4. **`std::print` (C++23) — прямой вывод.**
   `std::print("Point: {}\n", p)` работает, потому что `Point`
   имеет `formatter`. Не нужно создавать промежуточную строку.

5. **`std::format_to` — запись в произвольный iterator.**
   `std::format_to(std::back_inserter(out), "{}", p)` пишет в
   `std::string` через `back_inserter`. Тест `FormatTo`.

## Ограничения

1. **GCC 14 поддерживает `<format>` и `std::print`.**
   Clang 18 с `libc++` может не найти `<format>` или `<print>` —
   проверьте сборку на Clang отдельно. Если не компилируется —
   используйте GCC или замените `std::print` на
   `std::cout << std::format(...)`.

2. **`std::formatter` не заменяет `operator<<`.**
   Это разные механизмы. `std::format` использует `formatter`,
   `std::cout <<` — `operator<<`. Если у типа есть и то, и другое,
   они работают независимо.

3. **`parse()` должен вернуть итератор на `}`.**
   Если `parse()` вернёт не тот итератор, `std::format` может
   упасть с исключением или UB. В примере `parse()` пропускает
   всё до `}` — это безопасно, но не поддерживает сложные spec.

## См. также

- [Result](../result/README.md) — `std::expected`; `formatter` можно
  специализировать и для `Result<T>`, чтобы печатать ошибки.
- [Generator](../generator/README.md) — `std::generator`;
  `formatter` можно специализировать для генераторов (но это
  одноразовые диапазоны).
- [Expression Templates](../expression_templates/README.md) —
  ленивые вычисления; `formatter` для выражений не нужен, но
  можно.
- [docs/notes.md](../../docs/notes.md) — заметки по `cpp23/`.