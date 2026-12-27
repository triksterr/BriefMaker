# T-009-ctor-initializers — Исключение списка инициализации конструктора из сигнатуры брифа

Создана: 2026-12-27
Изменена: 2026-12-27
Фаза/этап: Уточнение формата брифа C++

## Цель
В брифе C++ сигнатура конструктора не должна включать список инициализации (`: m_a(...), m_b(...)`), при этом `= delete`, `= default`, `override`, `final`, `noexcept`, `const` и trailing return type должны сохраняться.

## Область (scope)
Создавать/изменять:
- `src/main.cpp` — обрезка сигнатуры `function_definition` по `field_initializer_list` (наряду с `compound_statement`/`try_statement`).
- `tests/cases/**`, `tests/expected/**` — новые golden-кейсы и эталоны EN + RU.
- `tasks/T-009-ctor-initializers*.md`, `tasks/!TODO.md`.
- `doc/file_structure.md`, `doc/file_structure.txt` — перегенерация.

**Не трогать!**: `js/**` (синхронизация — T-004), пользовательские/read-only файлы, `build/`, `out/`.

## Контекст и ссылки
Замечание Alex по `C:\Users\Alex\Documents\prog\mylogger\src\App.cpp` (бриф `App.cpp.brief.md`, строка 42): в заголовок конструктора `Application` попадал список инициализации с лямбдами. Пример текущего ошибочного вывода:
`## Метод: mylogger::Application::explicit Application(HINSTANCE instance, bool secretProtectionEnabled) : m_instance(instance) , ...`

Ожидаемый вывод:
`## Метод: mylogger::Application::explicit Application(HINSTANCE instance, bool secretProtectionEnabled)`
(диапазон строк сущности остаётся прежним — 95–109).

## Требования к поведению
1. Для `function_definition` сигнатура обрезается по самому раннему из дочерних узлов `compound_statement`, `try_statement`, `field_initializer_list`.
2. Список инициализации конструктора (включая многострочный и с лямбдами) в сигнатуру не попадает.
3. `= delete`, `= default`, `override`, `final`, `noexcept`, `const`, trailing return type и параметры по умолчанию сохраняются.
4. JS-версия не меняется в этой задаче (паритет обеспечивается в T-004).

## Тесты
- `scripts\build.bat Debug/Release` → `EXIT=0`
- `scripts\test.bat Debug/Release` → `EXIT=0`
- `scripts\pvs_check.bat Release` → замечаний по `src/main.cpp` 0
- Новые golden-кейсы `tests/cases/ctor_initializers.h` и `.cpp`: конструктор с многострочным списком инициализации и лямбдами, `= default`, `= delete`, `override`, `noexcept`, `const`; эталоны EN + RU.

## Критерии готовности (Definition of Done)
[ ] Список инициализации не попадает в сигнатуру в брифе
[ ] `= delete`/`= default`/`override`/`noexcept`/`const` сохранены в брифе
[ ] Добавлены golden-кейсы и эталоны EN + RU для всех новых кейсов
[ ] Шаг 1: `scripts/build.bat Debug` и `Release` → `EXIT=0`
[ ] Шаг 1: `scripts/test.bat Debug` и `Release` → `EXIT=0`
[ ] Шаг 2: ревьюер подтвердил выполнение (отчёт в логе)
[ ] Итоговый коммит создан, hash указан в логе
