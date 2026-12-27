# BriefMaker 🗺️
**AI-Friendly Code Indexer & AST Summarizer for C++ and JavaScript**

[🇷🇺 Русская версия](#briefmaker-генератор-структурных-брифов-файлов-кода-для-ии-агентов) | [🇬🇧 English](#briefmaker-ai-friendly-code-indexer--ast-summarizer)

---

# 🇬🇧
## BriefMaker: AI-Friendly Code Indexer & AST Summarizer

### 🤔 The Problem
Modern AI coding assistants (like Cursor, Cline, Aider, or custom LLM agents) are powerful, but they hit a bottleneck: **context window limits and token costs**.
Feeding a 5,000-line C++ or JavaScript file to an AI just to change one function is expensive, slow, and often leads to hallucinations or imprecise patches.

### 💡 The Solution
**BriefMaker** is a fast CLI utility that reads source code, builds an AST with [Tree-sitter](https://tree-sitter.github.io/), and produces a lightweight table of contents (`.brief.md`).

Instead of reading the whole file, an AI agent reads the brief, understands the structure, and requests only the lines it needs to modify.

The tool is available in **two identical versions**:
- **C++ version** (`BriefMaker.exe`) — a standalone executable with zero runtime dependencies.
- **Node.js version** (`js/briefmaker.js`) — a cross-platform JavaScript implementation.

Both versions produce **byte-identical `.brief.md` output** for C++ and JavaScript files, including localized labels.

### ✨ Key Features
- 🧠 **AI-Optimized Output:** classes, methods, functions, fields, constants, macros, type aliases, enums, and enumerators with exact start/end line numbers.
- 🌳 **AST-Based Parsing:** powered by Tree-sitter; handles nested scopes, macros, templates, and strings.
- 💬 **Smart Comment Extraction:** extracts leading blocks of consecutive comments (`///`, `//!`, `//`, `/* */`, `/** */`, `/*! */`) and same-line trailing comments (`//`, `///<`, `//!<`, `/**<`, `/*!<`), cleans Doxygen tags (`@brief`, `@details`, `@param`, `@return`) and strips decoration markers without duplicating comments.
- 🧹 **Noise Reduction:** decorative separators (`// ====`, `// ----`) are filtered out; a blank line breaks a leading comment block.
- 🏗️ **Context Aware:** C++ namespaces, anonymous namespaces, classes/structs, out-of-class qualified definitions (`Class::method`), templates, `enum`/`enum class`; JS classes, scopes, factories, getters/setters, exports.
- ⚡ **Zero Runtime Dependencies (C++ version):** statically linked MSVC runtime (`/MT`); just run the `.exe`.
- 🌐 **Cross-Platform (Node.js version):** Windows, Linux, macOS via Node.js.
- 📦 **Multi-Language:** supports modern **C++** and **JavaScript/TypeScript**.
- 🚀 **Mass Generation Scripts:** PowerShell and Node.js scripts to index whole projects in one command.
- 🛡️ **Safety First:** built-in protection against running in system directories (e.g., `C:\Windows`).
- 🌍 **Localized Output:** English by default; Russian interface and labels via `-ru`.

### 🆕 What's New in 1.1.0
- Fixed multi-line Doxygen and plain comment extraction (previously only one line could be attached).
- Fixed duplicated/misattached inline comments; trailing comments (`///<`, `//!<`, `/**<`, `/*!<`) are cleaned properly.
- Fixed anonymous namespace prefixes (`ns::::` no longer appears); free functions/constants in namespaces are classified as `Function`/`Constant`, while class/struct members stay `Method`/`Field`.
- Added `template_declaration` support (templates and multi-line `template <...>` headers are indexed, with their documentation).
- Added `enum` / `enum class` support: `# Enum: ...` and `## Enumerator: ...` with comments and line numbers.
- Constructor initializer lists are excluded from signatures; `= default`, `= delete`, `override`, `final`, `noexcept`, `const` are preserved.
- JS version synchronized with the C++ logic; parity is checked for all supported file types.
- Added Russian comments/Doxygen to both implementations and 84 golden/smoke checks (`tests/cases`, `tests/expected`).

### 📄 Supported Files and Entities
Supported extensions:
- C/C++ parser: `.cpp`, `.h`, `.hpp`, `.cc`
- JavaScript parser: `.js`, `.jsx`, `.ts`

Entity types (English / Russian with `-ru`):
| English | Russian | Heading |
|---|---|---|
| Class | Класс | `#` |
| Function | Функция | `#` |
| Macro | Макрос | `#` |
| Constant | Константа | `#` |
| TypeAlias | Псевдоним типа | `#` |
| Enum | Перечисление | `#` |
| Method | Метод | `##` |
| Method (getter) | Метод (геттер) | `##` |
| Method (setter) | Метод (сеттер) | `##` |
| Field | Поле | `##` |
| Enumerator | Элемент | `##` |

Example enum output:
```markdown
# Enum: demo::Color
Enum description
Lines: 10 - 15

## Enumerator: demo::Color::Red
Red color description
Line: 12
```

**Limitation:** JSDoc type annotations in `@param {string} name` / `@returns` are not parsed yet; use `@param name` and `@return` (tracked as a future task).

### 🖼️ Example Output

**Input (`user.js`):**
```javascript
/**
 * Represents a system user
 * @param name User's full name
 */
class User {
    // ==========================================
    constructor(name) { this.name = name; }

    // Returns formatted greeting
    getGreeting() { return `Hello, ${this.name}`; }
}
```

**Generated (`user.js.brief.md`):**
```markdown
File: user.js

# Class: User
Represents a system user
name: User's full name
Lines: 5 - 11

## Method: User.constructor(name)
Lines: 7

## Method: User.getGreeting()
Returns formatted greeting
Lines: 10
```
*The decorative `// ====` separator is automatically filtered out.*

---

### 🚀 Usage: Single File

**C++ version (Windows/Linux/macOS binary):**
```bash
BriefMaker.exe path/to/MyClass.cpp           # English output
BriefMaker.exe path/to/MyClass.cpp -ru       # Russian output
BriefMaker.exe path/to/script.js out/        # Save to specific directory
```

**Node.js version:**
```bash
node js/briefmaker.js path/to/MyClass.cpp
node js/briefmaker.js path/to/script.js -ru
```

Output file name defaults to `<source_name>.brief.md` next to the source (or in the specified output directory).

---

### 📂 Usage: Mass Project Indexing

BriefMaker includes scripts (`all-briefs.ps1` / `all-briefs.js`) that scan entire projects while respecting ignore rules and skipping folders such as `node_modules`, `build`, and `out`.

#### 1. Interactive Mode (First Run)
Run the script without arguments. It asks for the project root and offers to save a configuration file.

```powershell
# Windows (PowerShell or CMD wrapper)
.\all-briefs.ps1
# or
all-briefs.bat

# Cross-platform (Node.js)
node js/all-briefs.js
```

#### 2. Mirror Mode (Shadow Directory)
Use `-out` to generate a clean mirror of the project structure containing **only** brief files — useful for feeding context to AI agents without exposing source code.

```powershell
.\all-briefs.ps1 -out .briefs
# Creates a .briefs/ folder mirroring the src/ structure
```

#### 3. Configuration (`.briefmaker.json`)
On the first interactive run, the script creates `.briefmaker.json` in the project root. Subsequent runs use these settings automatically (no questions), suitable for CI/CD or AI-agent automation.

```json
{
  "root": ".",
  "extensions": [".c", ".cpp", ".cc", ".h", ".hpp", ".js", ".jsx", ".ts"],
  "ignore": ["node_modules", "build", "out", "libs", ".git", ".briefs"],
  "lang": "en",
  "outDir": null
}
```

#### 4. Clear ALL brief files in a project

Use `utils/del-briefs.bat`. Run it from the project root to delete all `.brief.md` files recursively, or from a selected source folder and its subfolders.

---

### 🛠️ Building from Source

**Prerequisites:**
- CMake 3.15+, C++17 compiler (MSVC, GCC, or Clang), Git (for the C++ version)
- Node.js 18+ (for the Node.js version)

#### C++ Version
```bash
git clone --recursive https://github.com/triksterr/BriefMaker.git
cd BriefMaker
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```
*`CMakeLists.txt` statically links the runtime (`/MT` on MSVC), making the resulting `.exe` self-contained.*

Visual Studio 2022 solution (Windows x64):
```powershell
msbuild BriefMaker.sln /p:Configuration=Release /p:Platform=x64
```

Helper scripts (Windows):
- `scripts\configure.bat [Debug|Release]` — configure CMake in `build\`
- `scripts\build.bat [Debug|Release]` — build BriefMaker
- `scripts\test.bat [Debug|Release]` — build and run all checks (smoke, golden C++, JS/C++ parity; logs in `build\logs\`)
- `scripts\pvs_check.bat [Debug|Release]` — run PVS-Studio analysis; reports in `build\logs\pvs_<Config>.plog(.txt)`

Golden tests live in `tests/cases/` with EN + RU expected briefs in `tests/expected/{en,ru}/`.

#### Node.js Version
```powershell
cd js
# Use --legacy-peer-deps to resolve tree-sitter version conflicts
npm install --legacy-peer-deps
```

### 🤖 Automated Releases (GitHub Actions)
This project uses **GitHub Actions** to automatically build and publish binaries for **Windows (x64)**, **macOS (Intel)**, and **macOS (Apple Silicon)** whenever a version tag such as `v1.1.0` is pushed. Ready-to-use executables are available on the [Releases Page](../../releases).

---

# 🇷🇺
## BriefMaker: Генератор структурных брифов файлов кода для ИИ-агентов

### 🤔 Проблема
Современные ИИ-ассистенты для разработчиков (Cursor, Cline, Aider или кастомные LLM-агенты) мощны, но сталкиваются с ограничением: **лимиты контекстного окна и стоимость токенов**.
Скармливать ИИ файл на 5000 строк C++ или JavaScript только ради изменения одной функции — дорого, медленно и часто приводит к галлюцинациям или неточным патчам.

### 💡 Решение
**BriefMaker** — быстрая консольная утилита, которая читает исходный код, строит AST с помощью [Tree-sitter](https://tree-sitter.github.io/) и генерирует легковесное **оглавление (`.brief.md`)**.

Вместо чтения всего файла ИИ-агент читает бриф, понимает структуру и запрашивает только нужные строки для изменения.

Инструмент доступен в **двух идентичных версиях**:
- **C++ версия** (`BriefMaker.exe`) — автономный исполняемый файл без внешних зависимостей.
- **Node.js версия** (`js/briefmaker.js`) — кроссплатформенная JavaScript-реализация.

Обе версии дают **побайтово идентичный `.brief.md`** для C++ и JavaScript, включая локализованные метки.

### ✨ Ключевые особенности
- 🧠 **Оптимизация для ИИ:** классы, методы, функции, поля, константы, макросы, псевдонимы типов, перечисления и элементы перечислений с точными номерами начальной и конечной строк.
- 🌳 **Разбор по AST:** на базе Tree-sitter; понимает вложенные скоупы, макросы, шаблоны и строковые литералы.
- 💬 **Умное извлечение комментариев:** ведущие блоки подряд идущих комментариев (`///`, `//!`, `//`, `/* */`, `/** */`, `/*! */`) и хвостовые комментарии на той же строке (`//`, `///<`, `//!<`, `/**<`, `/*!<`); очистка Doxygen-тегов (`@brief`, `@details`, `@param`, `@return`) и маркеров разметки без дублирования.
- 🧹 **Устранение шума:** декоративные разделители (`// ====`, `// ----`) отбрасываются; пустая строка разрывает блок ведущих комментариев.
- 🏗️ **Понимание контекста:** C++ namespace, анонимные namespace, классы/структуры, квалифицированные определения вне класса (`Class::method`), шаблоны, `enum`/`enum class`; JS-классы, скоупы, фабрики, геттеры/сеттеры, экспорты.
- ⚡ **Ноль зависимостей при запуске (C++):** статическая линковка рантайма MSVC (`/MT`); достаточно запустить `.exe`.
- 🌐 **Кроссплатформенность (Node.js):** Windows, Linux, macOS через Node.js.
- 📦 **Мультиязычность:** современный **C++** и **JavaScript/TypeScript**.
- 🚀 **Скрипты массовой генерации:** PowerShell и Node.js скрипты для индексации целых проектов одной командой.
- 🛡️ **Безопасность:** защита от запуска в системных директориях (например, `C:\Windows`).
- 🌍 **Локализация:** английский по умолчанию; русский интерфейс и метки через `-ru`.

### 🆕 Что нового в 1.1.0
- Исправлено извлечение многострочных Doxygen-комментариев и обычных комментариев (раньше привязывалась только одна строка).
- Исправлено дублирование и неверная привязка инлайн-комментариев; корректно очищаются `///<`, `//!<`, `/**<`, `/*!<`.
- Исправлены префиксы анонимных namespace (`ns::::` больше не появляется); свободные функции/константы в namespace классифицируются как `Функция`/`Константа`, члены class/struct — как `Метод`/`Поле`.
- Добавлена поддержка `template_declaration` (шаблоны и многострочные `template <...>` индексируются вместе с документацией).
- Добавлена поддержка `enum` / `enum class`: `# Перечисление: ...` и `## Элемент: ...` с комментариями и строками.
- Списки инициализации конструкторов исключены из сигнатур; `= default`, `= delete`, `override`, `final`, `noexcept`, `const` сохраняются.
- JS-версия синхронизирована с C++; паритет проверяется на всех поддерживаемых типах файлов.
- В обе реализации добавлены русские комментарии/Doxygen; добавлено 84 golden/smoke-проверки (`tests/cases`, `tests/expected`).

### 📄 Поддерживаемые файлы и сущности
Поддерживаемые расширения:
- C/C++ парсер: `.cpp`, `.h`, `.hpp`, `.cc`
- JavaScript парсер: `.js`, `.jsx`, `.ts`

Типы сущностей (английский / русский при `-ru`):
| English | Русский | Заголовок |
|---|---|---|
| Class | Класс | `#` |
| Function | Функция | `#` |
| Macro | Макрос | `#` |
| Constant | Константа | `#` |
| TypeAlias | Псевдоним типа | `#` |
| Enum | Перечисление | `#` |
| Method | Метод | `##` |
| Method (getter) | Метод (геттер) | `##` |
| Method (setter) | Метод (сеттер) | `##` |
| Field | Поле | `##` |
| Enumerator | Элемент | `##` |

Пример вывода перечисления:
```markdown
# Перечисление: demo::Color
Описание перечисления
Стр: 10 - 15

## Элемент: demo::Color::Red
Описание красного цвета
Стр: 12
```

**Ограничение:** JSDoc-типы в `@param {string} name` / `@returns` пока не разбираются; используйте `@param name` и `@return` (заведено задачей на будущее).

### 🖼️ Пример вывода

**Вход (`user.js`):**
```javascript
/**
 * Represents a system user
 * @param name User's full name
 */
class User {
    // ==========================================
    constructor(name) { this.name = name; }

    // Returns formatted greeting
    getGreeting() { return `Hello, ${this.name}`; }
}
```

**Результат (`user.js.brief.md`):**
```markdown
File: user.js

# Class: User
Represents a system user
name: User's full name
Lines: 5 - 11

## Method: User.constructor(name)
Lines: 7

## Method: User.getGreeting()
Returns formatted greeting
Lines: 10
```
*Декоративный разделитель `// ====` автоматически отфильтровывается.*

---

### 🚀 Использование: Одиночный файл

**C++ версия (бинарник для Windows/Linux/macOS):**
```powershell
BriefMaker.exe path/to/MyClass.cpp           # Английский вывод
BriefMaker.exe path/to/MyClass.cpp -ru       # Русский вывод
BriefMaker.exe path/to/script.js out/        # Сохранить в конкретную папку
```

**Node.js версия:**
```powershell
node js/briefmaker.js path/to/MyClass.cpp
node js/briefmaker.js path/to/script.js -ru
```

Имя файла результата по умолчанию — `<имя_исходника>.brief.md` рядом с исходником (или в указанной папке вывода).

---

### 📂 Использование: Массовая индексация проекта

BriefMaker включает скрипты (`all-briefs.ps1` / `all-briefs.js`) для сканирования целых проектов с учётом правил игнорирования и пропуском папок `node_modules`, `build`, `out` и т.п.

#### 1. Интерактивный режим (первый запуск)
Запустите скрипт без аргументов. Он спросит корень проекта и предложит сохранить файл конфигурации.

```powershell
# Windows (PowerShell или CMD через .bat-обёртку)
.\all-briefs.ps1
# или
all-briefs.bat

# Кроссплатформенно (Node.js)
node js/all-briefs.js
```

#### 2. Режим «Зеркало»
Используйте `-out`, чтобы создать чистое зеркало структуры проекта, содержащее **только** файлы брифов. Удобно для передачи контекста ИИ-агентам без раскрытия исходного кода.

```powershell
.\all-briefs.ps1 -out .briefs
# Создаёт папку .briefs/, зеркалящую структуру src/
```

#### 3. Конфигурация (`.briefmaker.json`)
При первом интерактивном запуске скрипт создаёт `.briefmaker.json` в корне проекта. Последующие запуски автоматически используют эти настройки (без вопросов), что удобно для CI/CD и автоматизации ИИ-агентами.

```json
{
  "root": ".",
  "extensions": [".c", ".cpp", ".cc", ".h", ".hpp", ".js", ".jsx", ".ts"],
  "ignore": ["node_modules", "build", "out", "libs", ".git", ".briefs"],
  "lang": "en",
  "outDir": null
}
```

#### 4. Очистка проекта от брифов

Команда `utils/del-briefs.bat` удаляет все `.brief.md` файлы рекурсивно при запуске из корня проекта. Также можно очистить брифы только в выбранной папке и её подпапках, запустив команду в этой папке.

---

### 🛠️ Сборка из исходников

**Требования:**
- CMake 3.15+, компилятор C++17 (MSVC, GCC или Clang), Git (для C++ версии)
- Node.js 18+ (для Node.js версии)

#### C++ версия
```powershell
git clone --recursive https://github.com/triksterr/BriefMaker.git
cd BriefMaker
cmake -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```
*Примечание: `CMakeLists.txt` настроен на статическую линковку рантайма (`/MT` для MSVC), что делает итоговый `.exe` полностью автономным.*

Решение Visual Studio 2022 (Windows x64):
```powershell
msbuild BriefMaker.sln /p:Configuration=Release /p:Platform=x64
```

Вспомогательные скрипты (Windows):
- `scripts\configure.bat [Debug|Release]` — конфигурация CMake в `build\`
- `scripts\build.bat [Debug|Release]` — сборка BriefMaker
- `scripts\test.bat [Debug|Release]` — сборка и все проверки (smoke, golden C++, parity JS/C++; логи в `build\logs\`)
- `scripts\pvs_check.bat [Debug|Release]` — запуск PVS-Studio; отчёты в `build\logs\pvs_<Config>.plog(.txt)`

Golden-тесты находятся в `tests/cases/`, эталоны EN + RU — в `tests/expected/{en,ru}/`.

#### Node.js версия
```powershell
cd js
# Используем --legacy-peer-deps для разрешения конфликтов версий tree-sitter
npm install --legacy-peer-deps
```

### 🤖 Автоматические релизы (GitHub Actions)
Проект использует **GitHub Actions** для автоматической сборки и публикации бинарников для **Windows (x64)**, **macOS (Intel)** и **macOS (Apple Silicon)** при пуше тега версии, например `v1.1.0`. Готовые исполняемые файлы доступны на [Странице релизов](../../releases).

---

## 🤝 Contributing / Вклад
Feel free to open issues or submit pull requests!
*Открывайте Issues или присылайте Pull Request!*

## 📄 License / Лицензия
MIT License. Free for personal and commercial use.
*Свободно для личного и коммерческого использования.*
