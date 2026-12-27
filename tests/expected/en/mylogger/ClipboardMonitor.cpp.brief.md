File: ClipboardMonitor.cpp

# Class: mylogger::ClipboardScope
RAII-обёртка открытия буфера обмена с повтором при занятости.
Lines: 17 - 56

## Method: mylogger::ClipboardScope::explicit ClipboardScope(HWND owner)
Пытается открыть буфер обмена (до 5 попыток с короткой паузой).
owner: Окно-владелец (может быть nullptr).
Lines: 22 - 33

## Method: mylogger::ClipboardScope::~ClipboardScope()
Закрывает буфер обмена, если он был открыт.
Lines: 36 - 42

## Method: mylogger::ClipboardScope::ClipboardScope(const ClipboardScope&) = delete;
Line: 44

## Method: mylogger::ClipboardScope::ClipboardScope& operator=(const ClipboardScope&) = delete;
Line: 45

## Method: mylogger::ClipboardScope::bool isOpen() const noexcept
Проверяет, открыт ли буфер обмена.
Returns: true, если OpenClipboard succeeded.
Lines: 49 - 52

## Field: mylogger::ClipboardScope::bool m_isOpen = false;
Признак открытого буфера обмена.
Line: 55

# Function: mylogger::std::wstring readUnicodeClipboardText()
Читает CF_UNICODETEXT из открытого буфера обмена.
Returns: Текст UTF-16 либо пустая строка.
Lines: 60 - 77

# Function: mylogger::std::wstring readFileDropClipboardText()
Читает CF_HDROP и формирует строки `[file] <полный путь>`.
Returns: Текст блока файлов либо пустая строка.
Lines: 81 - 112

# Function: mylogger::std::wstring readAnsiClipboardText()
Читает CF_TEXT (ANSI) из открытого буфера обмена.
Returns: Текст UTF-16 либо пустая строка.
Lines: 116 - 133

# Function: mylogger::bool isClipboardExcludedFromMonitoring()
Проверяет форматы исключения буфера (вызывать при открытом буфере обмена).
Returns: true, если содержимое нужно исключить из логирования.
Lines: 137 - 172

# Function: mylogger::std::wstring normalizeClipboardLineEndings(std::wstring_view text)
Lines: 175 - 202

# Function: mylogger::std::wstring formatClipboardFileList(const std::vector<std::wstring>& filePaths)
Lines: 204 - 221

# Function: mylogger::std::wstring decodeClipboardAnsiText(std::string_view text)
Lines: 223 - 246

# Function: mylogger::bool isClipboardExcludedByHistoryFlag(std::uint32_t value) noexcept
Lines: 248 - 251

## Method: mylogger::ClipboardDeduplicator::ClipboardDeduplicator(std::size_t maxEntries) : m_maxEntries(maxEntries)
Lines: 253 - 256

## Method: mylogger::bool ClipboardDeduplicator::contains(std::wstring_view text) const
Lines: 258 - 274

## Method: mylogger::void ClipboardDeduplicator::remember(std::wstring_view text)
Lines: 276 - 294

## Method: mylogger::void ClipboardDeduplicator::clear()
Lines: 296 - 299

## Method: mylogger::std::size_t ClipboardDeduplicator::size() const noexcept
Lines: 301 - 304

## Method: mylogger::ClipboardMonitor::ClipboardMonitor( LogWriter& writer, std::size_t maxEntries, bool secretProtectionEnabled) : m_writer(writer) , m_secretProtectionEnabled(secretProtectionEnabled) , m_dedup(maxEntries)
Lines: 306 - 314

## Method: mylogger::ClipboardMonitor::~ClipboardMonitor()
Lines: 316 - 319

## Method: mylogger::bool ClipboardMonitor::start(HWND window)
Lines: 321 - 336

## Method: mylogger::void ClipboardMonitor::stop()
Lines: 338 - 346

## Method: mylogger::bool ClipboardMonitor::isListening() const noexcept
Lines: 348 - 351

## Method: mylogger::bool ClipboardMonitor::handleClipboardUpdate()
Lines: 353 - 360

## Method: mylogger::bool ClipboardMonitor::processClipboardChange()
Lines: 362 - 409

