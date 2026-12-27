# T-001-harness-setup — Харнес, проектная обвязка и система задач
READONLY!

Создана: 2026-12-26
Изменена: 2026-12-26
Фаза/этап: Подготовка инфраструктуры

## Цель
Сформировать рабочий харнес проекта BriefMaker (правила, задачи, OpenCode-агенты/команды/навыки) и перенести полезные утилиты/скрипты из `mylogger` и `prj_template`, не затрагивая пользовательские файлы и исправления.

## Область (scope)
Создавать/изменять:
- `AGENTS.md`, `doc/Coding_rules.md`
- `tasks/**`
- `.opencode/**`
- `scripts/**`
- `utils/txtEdit/**`, `utils/mass/**` (копии из mylogger)
- `.gitignore`, `.briefmaker.json`, `utils/!briefs.bat`, `utils/new-config.bat`

**Не трогать!**:
- пользовательские незакоммиченные файлы: `doc/todo.md`, `doc/!fs.bat`, `doc/file_structure.md`, `doc/file_structure.txt`, `doc/prj_path.txt`, `prj_path.bat`, `utils/common/gen_file_structure.py` и всё содержимое `utils/common/`;
- существующие исходники `src/main.cpp`, `js/briefmaker.js` (их правка — в T-002/T-003);
- `build/`, `out/`, `js/node_modules/`.

## Контекст и ссылки
Основа: `C:\Users\Alex\Documents\prog\mylogger` (`AGENTS.md`, `tasks/`, `scripts/`, `utils/`), `C:\Users\Alex\Documents\prog\prj_template` (`Harness.md`, `doc/`), `doc/todo.md`.

Решения Alex (2026-12-26):
- Харнес в полном составе: AGENTS.md + Coding_rules, система задач, .opencode агенты/команды, скрипты сборки/тестов и doc/!fs.bat, утилиты из mylogger.
- Git-процесс: коммиты в `master` после зелёных тестов.
- ID моделей в `.opencode` не фиксировать — агенты наследуют модель сессии.
- Созданные Alex файлы и его правки не удалять.

## Рабочий цикл (специфика задачи)
1. Сверить состав и формат `.opencode` с документацией OpenCode V2 (`https://opencode.ai/docs/`): агенты — `.opencode/agents/*.md`, команды — `.opencode/commands/*.md`, навыки — `.opencode/skills/<id>/SKILL.md`, конфиг — `.opencode/opencode.json` с `$schema: https://opencode.ai/config.json`; не использовать legacy-поля (`permission`, `tools`, `maxSteps`, `prompt`, `model` не задавать).
2. Скопировать `utils/txtEdit` и `utils/mass` из mylogger без изменений.
3. Адаптировать `scripts/configure.bat`, `scripts/build.bat`, `scripts/test.bat` под CMake BriefMaker (`build/`, VS2022 x64, логи в `build/logs/`), добавить обёртку PVS-Studio.
4. Создать задачи T-002 (C++ исправления + golden-тесты) и T-003 (JS паритет) с полными постановками и логами.
5. Проверить сборку и тесты.

**Обязательно:** перед изменением существующих файлов сверить `git status --porcelain`; не перезаписывать пользовательские незакоммиченные файлы.

## Тесты
- `scripts/configure.bat Debug` → `EXIT=0`
- `scripts/build.bat Debug` → `EXIT=0`
- `scripts/test.bat Debug` → `EXIT=0` (smoke-проверка C++/JS; golden-тесты появятся в T-002)
- Проверка валидности JSON `.opencode/opencode.json` и `.briefmaker.json`.
- Проверка наличия всех файлов харнеса и отсутствия удалённых пользовательских файлов.

## Результат
- `AGENTS.md`, `doc/Coding_rules.md`
- `tasks/` (README, шаблоны, !TODO.md, T-001…T-003)
- `.opencode/` (opencode.json, agents, commands, skills)
- `scripts/` (configure/build/test, run_tests, pvs_check)
- `utils/txtEdit`, `utils/mass`
- обновлённый `.gitignore`, `.briefmaker.json`

## Критерии готовности (Definition of Done)
[ ] Все перечисленные файлы харнеса созданы
[ ] `.opencode/opencode.json` валидный JSON с `$schema` и без жёстких ID моделей
[ ] `scripts/build.bat Debug` → `EXIT=0`
[ ] `scripts/test.bat Debug` → `EXIT=0`
[ ] Пользовательские файлы из `git status --porcelain` не удалены и не потеряны
[ ] Коммит создан, hash указан в логе
