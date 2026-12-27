Файл: ClipboardMonitor.cpp

# Класс: mylogger::ClipboardScope
RAII-обёртка открытия буфера обмена с повтором при занятости.
Стр: 17 - 56

## Метод: mylogger::ClipboardScope::explicit ClipboardScope(HWND owner)
Пытается открыть буфер обмена (до 5 попыток с короткой паузой).
owner: Окно-владелец (может быть nullptr).
Стр: 22 - 33

## Метод: mylogger::ClipboardScope::~ClipboardScope()
Закрывает буфер обмена, если он был открыт.
Стр: 36 - 42

## Метод: mylogger::ClipboardScope::ClipboardScope(const ClipboardScope&) = delete;
Стр: 44

## Метод: mylogger::ClipboardScope::ClipboardScope& operator=(const ClipboardScope&) = delete;
Стр: 45

## Метод: mylogger::ClipboardScope::bool isOpen() const noexcept
Проверяет, открыт ли буфер обмена.
Возвращает: true, если OpenClipboard succeeded.
Стр: 49 - 52

## Поле: mylogger::ClipboardScope::bool m_isOpen = false;
Признак открытого буфера обмена.
Стр: 55

# Функция: mylogger::std::wstring readUnicodeClipboardText()
Читает CF_UNICODETEXT из открытого буфера обмена.
Возвращает: Текст UTF-16 либо пустая строка.
Стр: 60 - 77

# Функция: mylogger::std::wstring readFileDropClipboardText()
Читает CF_HDROP и формирует строки `[file] <полный путь>`.
Возвращает: Текст блока файлов либо пустая строка.
Стр: 81 - 112

# Функция: mylogger::std::wstring readAnsiClipboardText()
Читает CF_TEXT (ANSI) из открытого буфера обмена.
Возвращает: Текст UTF-16 либо пустая строка.
Стр: 116 - 133

# Функция: mylogger::bool isClipboardExcludedFromMonitoring()
Проверяет форматы исключения буфера (вызывать при открытом буфере обмена).
Возвращает: true, если содержимое нужно исключить из логирования.
Стр: 137 - 172

# Функция: mylogger::std::wstring normalizeClipboardLineEndings(std::wstring_view text)
Стр: 175 - 202

# Функция: mylogger::std::wstring formatClipboardFileList(const std::vector<std::wstring>& filePaths)
Стр: 204 - 221

# Функция: mylogger::std::wstring decodeClipboardAnsiText(std::string_view text)
Стр: 223 - 246

# Функция: mylogger::bool isClipboardExcludedByHistoryFlag(std::uint32_t value) noexcept
Стр: 248 - 251

## Метод: mylogger::ClipboardDeduplicator::ClipboardDeduplicator(std::size_t maxEntries) : m_maxEntries(maxEntries)
Стр: 253 - 256

## Метод: mylogger::bool ClipboardDeduplicator::contains(std::wstring_view text) const
Стр: 258 - 274

## Метод: mylogger::void ClipboardDeduplicator::remember(std::wstring_view text)
Стр: 276 - 294

## Метод: mylogger::void ClipboardDeduplicator::clear()
Стр: 296 - 299

## Метод: mylogger::std::size_t ClipboardDeduplicator::size() const noexcept
Стр: 301 - 304

## Метод: mylogger::ClipboardMonitor::ClipboardMonitor( LogWriter& writer, std::size_t maxEntries, bool secretProtectionEnabled) : m_writer(writer) , m_secretProtectionEnabled(secretProtectionEnabled) , m_dedup(maxEntries)
Стр: 306 - 314

## Метод: mylogger::ClipboardMonitor::~ClipboardMonitor()
Стр: 316 - 319

## Метод: mylogger::bool ClipboardMonitor::start(HWND window)
Стр: 321 - 336

## Метод: mylogger::void ClipboardMonitor::stop()
Стр: 338 - 346

## Метод: mylogger::bool ClipboardMonitor::isListening() const noexcept
Стр: 348 - 351

## Метод: mylogger::bool ClipboardMonitor::handleClipboardUpdate()
Стр: 353 - 360

## Метод: mylogger::bool ClipboardMonitor::processClipboardChange()
Стр: 362 - 409

