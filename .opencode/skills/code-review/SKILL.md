---
name: Code Review
description: Проверка изменений BriefMaker: область задачи, логика C++/JS, golden-тесты, PVS-Studio
---

# Код-ревью BriefMaker

1. Загрузи активную задачу и лог; проверь `git diff` и `git status --porcelain`.
2. Убедись, что изменения не выходят за «Область» задачи и не затрагивают пользовательские/read-only файлы.
3. Проверь:
   - паритет C++ (`src/main.cpp`) и JS (`js/briefmaker.js`);
   - обработку комментариев (ведущие/инлайн/Doxygen), namespace, анонимный namespace, шаблоны, enum;
   - краевые случаи: BOM, пустые файлы, CRLF/LF, вложенные комментарии, `///<`;
   - наличие и корректность golden-кейсов в `tests/cases/` и эталонов в `tests/expected/`.
4. Запусти:
   - `scripts/build.bat Debug`
   - `scripts/test.bat Debug`
   - при доступности PVS-Studio: `scripts/pvs_check.bat`
5. Сформируй находки в порядке важности: `[P1/P2/P3] файл:строка — суть, последствие, рекомендация`.
6. Отдельно укажи проверенные команды и остаточные риски.

Файлы не редактируй.
