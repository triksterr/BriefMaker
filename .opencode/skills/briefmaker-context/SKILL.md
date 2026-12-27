---
name: BriefMaker Context
description: Как использовать брифы BriefMaker и вспомогательные утилиты для экономии контекста
---

# Брифы и контекст BriefMaker

Для чтения больших файлов сначала используй брифы `.brief.md` в `doc/code/`:
- перегенерировать брифы: `utils/!briefs.bat` (из корня проекта);
- бриф одного файла: `utils/BriefMaker.bat src/main.cpp`;
- структура проекта: `doc/!fs.bat` (генерирует `doc/file_structure.md` и `.txt`).

Правила:
- Брифы и `doc/file_structure.md` не редактировать вручную — только перегенерировать.
- Для точений правок используй `utils/txtEdit/` (см. `README.md`); для массовых обходов — `utils/mass/`.
- Если в брифе некорректный вывод — это дефект BriefMaker: зафиксируй файл-пример и не обходи его ручной правкой брифа.
- `*.brief.md` и `doc/code/` не коммитить (см. `.gitignore`).
