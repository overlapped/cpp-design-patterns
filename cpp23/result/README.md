# Result (std::expected, C++23)

`Result<T>` — обёртка над `std::expected<T, Error>` с монадическими
операциями `and_then`, `transform`, `or_else`. Это современный
подход к обработке ошибок: вместо исключений или кодов возврата
функция возвращает `Result<T>`, который явно говорит «успех» или
«ошибка». В C++23 `std::expected` становится идиоматичным, и
`Result<T>` — тонкая обёртка над ним, добавляющая удобные цепочки.

## Файлы

- `result.hpp` — `Result<T>` (обёртка над `std::expected<T, Error>`),
  `Error` (строка с сообщением), `and_then`, `transform`, `or_else`;
  примеры `parse_age`, `validate_age`, `format_age`, `process_age`.
- `test.cpp` — проверяет успешный pipeline, ошибку парсинга, ошибку
  валидации, восстановление через `or_else` и `transform`.

## Ключевые идеи

1. **`Result<T>` — это `std::expected<T, Error>`.**
   `using Result = std::expected<T, Error>` (или тонкая обёртка).
   Успех хранит `T`, ошибка — `Error`. Никаких исключений в
   сигнатуре: тип явно говорит, что функция может вернуть ошибку.

2. **`and_then` — цепочка операций, которые могут упасть.**
   `parse_age(input).and_then(validate_age).and_then(format_age)`
   — если `parse_age` вернул ошибку, `validate_age` и `format_age`
   не вызываются, ошибка пробрасывается дальше. Это аналог
   `flatMap` в функциональных языках.

3. **`transform` — преобразование успешного значения.**
   `result.transform([](int age) { return age * 2; })` — если
   `result` успешен, применяет функцию к значению; если ошибка —
   пробрасывает её. В отличие от `and_then`, функция возвращает
   `T`, а не `Result<T>`.

4. **`or_else` — восстановление после ошибки.**
   `result.or_else([](const Error& e) -> Result<int> { return 0; })`
   — если `result` содержит ошибку, вызывает функцию и возвращает
   её результат; если успех — пробрасывает значение. Тест
   `OrElseRecovery` проверяет восстановление `parse_age("bad")`
   до `Result<int>(0)`.

5. **`process_age` — композиция через `and_then`.**
   `process_age(input)` = `parse_age(input).and_then(validate_age)
   .and_then(format_age)`. Каждый шаг возвращает `Result<T>`, и
   `and_then` пробрасывает ошибку дальше. `format_age` возвращает
   `Result<std::string>`, потому что форматирование тоже может
   упасть (например, `std::bad_alloc`). Тест `SuccessPipeline`.

## Ограничения

1. **`std::expected` требует C++23.**
   В C++20/17 аналог — `tl::expected` (библиотека) или ручная
   реализация `Result<T>` с `union` + тегом. В этом репозитории
   используется `std::expected`, потому что `CMAKE_CXX_STANDARD 23`.

2. **`Result<T>` не заменяет исключения везде.**
   Исключения лучше для «исключительных» ситуаций (out of memory,
   bug в коде). `Result<T>` лучше для **ожидаемых** ошибок
   (невалидный ввод, файл не найден). Смешивать их — нормально:
   `Result<T>` для бизнес-ошибок, исключения для catastrophic.

3. **Монадические операции — не серебряная пуля.**
   Длинные цепочки `and_then` могут быть менее читаемыми, чем
   `try/catch`. Всё зависит от контекста: в функциональном стиле
   `and_then` элегантен, в императивном — `try/catch` понятнее.

## См. также

- [Generator](../generator/README.md) — `std::generator`; тоже
  C++23-фича, но для ленивых последовательностей.
- [formatter](../formatter/README.md) — `std::formatter`; можно
  специализировать для `Result<T>`, чтобы печатать ошибки.
- [Fail Fast](../../principles/fail_fast/README.md) — контраст:
  исключения vs `Result<T>`.
- [docs/notes.md](../../docs/notes.md) — заметки по `cpp23/`.
