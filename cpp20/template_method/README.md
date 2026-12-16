# Template Method (C++20, CRTP + concepts)

Template Method в C++20 можно реализовать через **CRTP** (Curiously
Recurring Template Pattern) + `concepts`. Базовый класс — шаблон,
параметризованный наследником; `templateMethod()` вызывает шаги
через `static_cast<Derived*>(this)`, без vtable. `concept`
`StepProvider` проверяет, что наследник реализует все шаги.

## Файлы

- `template_method.hpp` — `StepProvider<T>` (concept: требует
  `step1()`/`step2()`/`step3()`), `AbstractClass<T>` с
  `templateMethod()` (вызывает шаги через `static_cast<T*>(this)`
  и `static_assert(StepProvider<T>)`), `ConcreteClass` с пустыми
  шагами.
- `test.cpp` — `Counter : public AbstractClass<Counter>` считает
  вызовы шагов; тест `ConceptBased` проверяет, что
  `templateMethod()` вызывает все три шага.

## Ключевые идеи

1. **CRTP: `AbstractClass<T>` параметризован наследником.**
   `class ConcreteClass : public AbstractClass<ConcreteClass>` —
   базовый класс «знает» про наследника. `templateMethod()`
   делает `static_cast<T*>(this)->step1()` — статическая
   диспетчеризация, без vtable.

2. **`StepProvider<T>` — concept.**
   `template<typename T> concept StepProvider = requires(T t) {
   { t.step1() } -> std::same_as<void>; ... };` — проверяет, что
   `T` реализует все три шага. Если нет — `static_assert` в
   `templateMethod()` даст внятную ошибку.

3. **`static_assert(StepProvider<T>)` — проверка на этапе
   компиляции.**
   `templateMethod()` содержит `static_assert(StepProvider<T>,
   "T must implement step1/step2/step3")`. Если наследник не
   реализовал шаг, компилятор скажет об этом **в теле**
   `templateMethod()`, а не в глубине шаблонных ошибок.

4. **Нет vtable — быстрее.**
   `static_cast<T*>(this)->step1()` — прямой вызов, компилятор
   может инлайнить. В классическом Template Method
   (`cpp11/template_method/`) вызов идёт через vtable — дороже.

5. **Наследник не может изменить порядок шагов.**
   `templateMethod()` вызывает `step1()`, `step2()`, `step3()` в
   фиксированном порядке. Как и в классической версии, наследник
   реализует только шаги.

## Ограничения

1. **CRTP требует, чтобы наследник был известен на этапе
   компиляции.**
   `AbstractClass<T>` — шаблон, `T` фиксирован. Нельзя сделать
   «динамический» Template Method, где наследник выбирается в
   runtime. Для этого — классическая версия с vtable.

2. **`static_assert` в теле `templateMethod()`, а не на классе.**
   `StepProvider<T>` проверяется при инстанцировании
   `templateMethod()`, а не при наследовании. Это компромисс:
   если `templateMethod()` не вызывается, ошибка не появится.
   Альтернатива — `requires StepProvider<T>` на классе, но это
   ломает CRTP (наследник ещё не полностью определён).

3. **CRTP и `const`-корректность.**
   В примере `step1()`/`step2()`/`step3()` — не `const`. Если
   нужны `const`-шаги, придётся добавить `const` в `StepProvider`
   и в `static_cast<const T*>(this)`. Это усложняет код.

## См. также

- [Template Method (C++11)](../../../cpp11/template_method/README.md) —
  классическая версия через vtable.
- [CRTP](../../../cpp20/crtp/README.md) — CRTP как идиома;
  Template Method (C++20) использует её.
- [NVI](../../../idioms/nvi/README.md) — Non-Virtual Interface;
  та же идея, но с vtable.
- [docs/notes.md](../../../docs/notes.md) — заметки по `cpp20/`.