#!/usr/bin/env python3
"""Генерация doc/file_structure.md на основе вывода `tree /F /A`.

Алгоритм:
1. Корень проекта читается из doc/prj_path.txt.
2. В корне проекта выполняется `chcp 65001 & tree /F /A`, результат
   сохраняется в doc/file_structure.txt (файл остаётся после работы).
3. Готовые строки дерева разбираются в структуру, служебные папки/файлы
   вырезаются, после чего префиксы перерисовываются в формате tree /A.
   Это убирает «висячие» вертикальные линии после исключения узлов.
4. Заголовок и комментарии переносятся из старого doc/file_structure.md.
   Комментарий привязан к относительному пути, а не к имени.
5. Старый файл сохраняется в doc/file_structure.md.bak.

Кодировки: вывод tree читается построчно (UTF-8 -> OEM -> CP1251),
старый .md — UTF-8 -> CP1251 -> CP866. Новый файл пишется в UTF-8.
"""
from __future__ import annotations

import re
import shutil
import subprocess
import sys
from pathlib import Path

# --- Конфигурация -----------------------------------------------------------
DOC_DIR = "doc"
FILE_STRUCTURE_NAME = "file_structure.md"
TREE_TXT_NAME = "file_structure.txt"
BACKUP_SUFFIX = ".bak"
PRJ_PATH_FILE_REL = Path("doc") / "prj_path.txt"

# Папки, которые вырезаются вместе с содержимым.
EXCLUDE_DIRS = {".git", "build", "x64", ".vs", "__pycache__", "out", "node_modules"}
EXCLUDE_DIR_PREFIXES = ("cmake-build-",)
# Файлы, которые вырезаются из дерева.
EXCLUDE_FILES = {FILE_STRUCTURE_NAME + BACKUP_SUFFIX}

# Заголовок на случай, если старого file_structure.md ещё нет.
DEFAULT_HEADER = [
    "# Текущая файловая структура проекта",
    "",
    "Изменения вносятся постоянно в процессе работы.",
    "Метка `[RO]` в комментариях означает readonly: правки только с явного разрешения Alex.",
    "Та же метка для папки распространяется на все содержащиеся в ней файлы, подпапки и файлы в них.",
    "Заголовок файла «ТОЛЬКО ДЛЯ ЧТЕНИЯ» или «READONLY» означает то же самое на уровне файла.",
    "Метки выставляет и снимает Alex или LLM по явному запросу с подтверждением Alex.",
    "",
]

# Строка дерева: необязательный префикс из | и пробелов, необязательный
# соединитель +--- или \---, затем имя. Для файлов соединителя нет.
TREE_ENTRY_RE = re.compile(r"^([| ]*)([+\\]---)?(.*)$")


class Node:
    """Узел дерева: файл или каталог."""

    __slots__ = ("name", "path", "is_dir", "files", "dirs")

    def __init__(self, name: str, path: str, is_dir: bool) -> None:
        self.name = name
        self.path = path          # относительный путь через '/'
        self.is_dir = is_dir
        self.files: list[Node] = []
        self.dirs: list[Node] = []


# --- Вспомогательные функции ------------------------------------------------

def normalize_key(path: str) -> str:
    """Канонический ключ комментария: '/' и без учёта регистра."""
    return path.replace("\\", "/").rstrip("/").casefold()


def get_oem_encoding() -> str:
    """OEM-кодировка консоли (на русской Windows обычно cp866)."""
    try:
        import ctypes

        cp = ctypes.windll.kernel32.GetOEMCP()
        if cp:
            return f"cp{cp}"
    except Exception:
        pass
    return "cp866"


def decode_tree_line(raw: bytes) -> str:
    """Построчное декодирование вывода tree.

    Даже после `chcp 65001` tree может писать имена в OEM-кодировке,
    поэтому UTF-8 проверяется первым, а при ошибке берётся OEM/CP1251.
    """
    for enc in ("utf-8-sig", "utf-8"):
        try:
            return raw.decode(enc)
        except UnicodeDecodeError:
            pass
    for enc in (get_oem_encoding(), "cp866", "cp1251"):
        try:
            return raw.decode(enc)
        except UnicodeDecodeError:
            pass
    return raw.decode("cp1251", errors="replace")


def read_tree_lines(txt_path: Path) -> list[str]:
    data = txt_path.read_bytes()
    return [decode_tree_line(line) for line in data.splitlines()]


def read_text_with_fallback(path: Path) -> str:
    data = path.read_bytes()
    for enc in ("utf-8-sig", "utf-8", "cp1251", "cp866"):
        try:
            return data.decode(enc)
        except UnicodeDecodeError:
            pass
    return data.decode("cp1251", errors="replace")


def find_project_root() -> tuple[Path, Path, str]:
    """Возвращает (корень, путь к prj_path.txt, содержимое prj_path.txt)."""
    script_dir = Path(__file__).resolve().parent
    candidates = [
        script_dir.parent.parent / PRJ_PATH_FILE_REL,  # utils/common -> корень
        Path.cwd() / PRJ_PATH_FILE_REL,                # запуск из корня
        script_dir.parent / PRJ_PATH_FILE_REL,
        script_dir / PRJ_PATH_FILE_REL,
    ]
    prj_path_file = next((c for c in candidates if c.is_file()), None)
    if prj_path_file is None:
        print("[ERROR] Файл с путём проекта не найден. Искались варианты:")
        for c in candidates:
            print(f"  - {c}")
        sys.exit(1)

    raw = read_text_with_fallback(prj_path_file).strip().strip('"').strip("'").strip()
    if not raw:
        print(f"[ERROR] Файл {prj_path_file} пустой.")
        sys.exit(1)

    root = Path(raw).resolve()
    if not root.is_dir():
        print(f"[ERROR] Путь из {prj_path_file} не является директорией: {root}")
        sys.exit(1)
    return root, prj_path_file, raw


def run_tree(project_root: Path, txt_path: Path) -> None:
    """Запускает tree /F /A из корня проекта и пишет вывод в txt_path."""
    txt_path.parent.mkdir(parents=True, exist_ok=True)
    command = "chcp 65001>nul & tree /F /A"
    with open(txt_path, "wb") as out:
        proc = subprocess.run(
            ["cmd", "/c", command],
            cwd=str(project_root),
            stdout=out,
            stderr=subprocess.PIPE,
        )
    if proc.returncode != 0:
        err = decode_tree_line(proc.stderr).strip()
        print(f"[WARN] tree вернул код {proc.returncode}: {err}")
    if not txt_path.is_file() or txt_path.stat().st_size == 0:
        print(f"[ERROR] Не удалось получить {txt_path}")
        sys.exit(1)


def parse_tree_line(line: str) -> tuple[str, str | None, str] | None:
    """Разбирает строку дерева.

    Возвращает (prefix, connector, name) или None для служебных строк:
    заголовка tree, корневой строки, разделителей и сообщений вида
    "No subfolders exist". У файлов connector = None.
    """
    m = TREE_ENTRY_RE.match(line)
    if not m:
        return None
    prefix, connector, rest = m.groups()
    name = rest.rstrip()
    if not name:
        return None
    # Служебные строки tree и корневая строка не имеют отступа/соединителя.
    if connector is None and len(prefix) < 4:
        return None
    return prefix, connector, name


def line_depth(prefix: str, connector: str | None) -> int:
    if connector is not None:
        return len(prefix) // 4
    # У файлов tree добавляет один визуальный уровень отступа.
    return max(0, len(prefix) // 4 - 1)


def is_excluded_dir(name: str) -> bool:
    return name in EXCLUDE_DIRS or name.startswith(EXCLUDE_DIR_PREFIXES)


def parse_tree(lines: list[str]) -> tuple[Node, set[str]]:
    """Строит дерево из строк tree /F /A, сразу вырезая исключения."""
    root = Node("", "", True)
    stack: list[Node] = []          # stack[d] — каталог на глубине d
    skip_depth: int | None = None   # глубина вырезаемого поддерева
    paths: set[str] = set()

    for line in lines:
        parsed = parse_tree_line(line)
        if parsed is None:
            continue
        prefix, connector, name = parsed
        is_dir = connector is not None
        depth = line_depth(prefix, connector)

        if skip_depth is not None:
            if depth > skip_depth:
                continue
            skip_depth = None

        if is_dir and is_excluded_dir(name):
            skip_depth = depth
            del stack[depth:]
            continue
        if not is_dir and name in EXCLUDE_FILES:
            continue

        if depth > len(stack):
            depth = len(stack)
        parent = stack[depth - 1] if depth > 0 else root
        path = f"{parent.path}/{name}" if parent.path else name

        if is_dir:
            node = Node(name, path, True)
            parent.dirs.append(node)
            del stack[depth:]
            stack.append(node)
        else:
            node = Node(name, path, False)
            parent.files.append(node)

        paths.add(normalize_key(path))

    return root, paths


def parse_old_structure(path: Path) -> tuple[list[str], dict[str, str]]:
    """Читает старый file_structure.md.

    Возвращает (заголовок, комментарии). Ключ комментария — относительный
    путь через '/', значение — хвост строки от конца имени (пробелы + #...).
    Поддерживаются оба формата: старый (соединители у файлов и папок,
    папки с завершающим '/') и новый (tree /A: файлы без соединителя).
    """
    if not path.is_file():
        return [], {}

    lines = read_text_with_fallback(path).splitlines()

    # Собираем все строки-элементы дерева, попутно определяя его начало.
    entries: list[dict] = []
    for line in lines:
        parsed = parse_tree_line(line)
        if parsed is None:
            continue
        prefix, connector, rest = parsed
        name_part, sep, comment = rest.partition("#")
        if sep:
            suffix = name_part[len(name_part.rstrip()):] + "#" + comment
        else:
            suffix = ""
        name = name_part.strip()
        if not name:
            continue
        entries.append(
            {
                "depth": line_depth(prefix, connector),
                "connector": connector,
                "name": name,
                "suffix": suffix,
            }
        )

    if not entries:
        return [], {}

    tree_start = next(
        i for i, line in enumerate(lines) if parse_tree_line(line) is not None
    )
    root_idx = None
    for i in range(tree_start - 1, -1, -1):
        if lines[i].strip():
            root_idx = i
            break
    header = lines[:root_idx] if root_idx is not None else lines[:tree_start]

    comments: dict[str, str] = {}
    stack: list[str] = []

    for idx, entry in enumerate(entries):
        depth = entry["depth"]
        name = entry["name"]

        # Определяем тип узла.
        if name.endswith("/"):
            is_dir = True
            name = name[:-1].rstrip()
        elif entry["connector"] is None:
            is_dir = False
        else:
            # Новый формат: у каталога есть соединитель, у файла — нет.
            # Если следующая строка глубже, это каталог. Пустой каталог
            # может быть принят за файл — на пути и комментарии это не влияет.
            next_depth = entries[idx + 1]["depth"] if idx + 1 < len(entries) else None
            is_dir = next_depth is not None and next_depth > depth

        if not name:
            continue
        if depth > len(stack):
            depth = len(stack)
        parent = stack[depth - 1] if depth > 0 else ""
        path = f"{parent}/{name}" if parent else name

        if entry["suffix"]:
            comments[normalize_key(path)] = entry["suffix"]

        if is_dir:
            del stack[depth:]
            stack.append(path)

    return header, comments


def prepare_header(header: list[str]) -> list[str]:
    """Гарантирует непустой заголовок и ровно одну пустую строку в конце."""
    result = list(header)
    while result and not result[-1].strip():
        result.pop()
    if not result:
        return list(DEFAULT_HEADER)
    result.append("")
    return result


def render_tree(root: Node, comments: dict[str, str]) -> tuple[list[str], set[str]]:
    """Рисует дерево в формате tree /A.

    Все соединители каталогов — '+---' (без обратного слэша).
    Текст комментариев не изменяется. Возвращает (строки, совпавшие ключи).
    """
    lines: list[str] = []
    matched: set[str] = set()

    def render_dir(node: Node, prefix: str) -> None:
        has_subdirs = bool(node.dirs)
        # Если есть подкаталоги, после файлов нужна вертикальная линия.
        file_component = "|   " if has_subdirs else "    "

        for file_node in node.files:
            line = prefix + file_component + file_node.name
            key = normalize_key(file_node.path)
            suffix = comments.get(key)
            if suffix:
                line += suffix
                matched.add(key)
            lines.append(line)

        if node.files:
            lines.append(prefix + file_component)

        for i, dir_node in enumerate(node.dirs):
            last = i == len(node.dirs) - 1
            line = prefix + "+---" + dir_node.name
            key = normalize_key(dir_node.path)
            suffix = comments.get(key)
            if suffix:
                line += suffix
                matched.add(key)
            lines.append(line)
            render_dir(dir_node, prefix + ("    " if last else "|   "))

    render_dir(root, "")
    return lines, matched


def main() -> None:
    print("=== Генерация file_structure.md ===")

    project_root, prj_path_file, prj_path_raw = find_project_root()
    print(f"[OK] Корень проекта: {project_root}")
    print(f"[OK] prj_path.txt: {prj_path_file}")

    doc_dir = project_root / DOC_DIR
    doc_dir.mkdir(parents=True, exist_ok=True)
    txt_path = doc_dir / TREE_TXT_NAME
    md_path = doc_dir / FILE_STRUCTURE_NAME
    backup_path = doc_dir / (FILE_STRUCTURE_NAME + BACKUP_SUFFIX)

    print(f"Запуск tree /F /A в {project_root} ...")
    run_tree(project_root, txt_path)
    print(f"[OK] Дерево записано: {txt_path}")

    root_node, tree_paths = parse_tree(read_tree_lines(txt_path))
    print(f"[OK] Записей в дереве (без исключённых): {len(tree_paths)}")

    header, comments = parse_old_structure(md_path)
    print(f"[OK] Комментариев в старом файле: {len(comments)}")

    header = prepare_header(header)
    tree_lines, matched = render_tree(root_node, comments)

    # Путь в prj_path.txt — единственное место, где нужна нормализация путей.
    root_line = prj_path_raw.replace("\\", "/")
    new_lines = header + [root_line] + tree_lines
    content = "\n".join(new_lines) + "\n"

    if md_path.is_file():
        shutil.copy2(md_path, backup_path)
        print(f"[OK] Бэкап: {backup_path}")
    else:
        print("[WARN] Старый file_structure.md не найден, бэкап не создан")

    md_path.write_text(content, encoding="utf-8")
    print(f"[OK] Новый файл: {md_path}")

    comment_keys = set(comments)
    print("--- Статистика ---")
    print(f"Перенесено комментариев: {len(matched)}")
    print(f"Старых путей не найдено: {len(comment_keys - tree_paths)}")
    print(f"Записей без комментариев: {len(tree_paths - comment_keys)}")
    print("=== Готово ===")


if __name__ == "__main__":
    main()
