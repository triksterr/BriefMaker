File: LogFile.h

# Enum: mylogger::LogFileStatus
Статус операции файлового писателя лога.
Lines: 15 - 23

## Enumerator: mylogger::LogFileStatus::Success
Line: 17

## Enumerator: mylogger::LogFileStatus::AlreadyOpen
Line: 18

## Enumerator: mylogger::LogFileStatus::NotOpen
Line: 19

## Enumerator: mylogger::LogFileStatus::PathUnavailable
Line: 20

## Enumerator: mylogger::LogFileStatus::OpenFailed
Line: 21

## Enumerator: mylogger::LogFileStatus::WriteFailed
Line: 22

# Class: mylogger::LogFile
Файловый писатель лога в UTF-8 с BOM и CRLF.
Lines: 26 - 68

## Method: mylogger::LogFile::LogFile() = default;
Line: 29

## Method: mylogger::LogFile::~LogFile();
Line: 30

## Method: mylogger::LogFile::LogFile(const LogFile&) = delete;
Line: 32

## Method: mylogger::LogFile::LogFile& operator=(const LogFile&) = delete;
Line: 33

## Method: mylogger::LogFile::LogFileStatus open(const std::wstring& filePath, std::string_view version, const LocalTime& createdAt);
Открывает файл в режиме дозаписи; для нового/пустого файла пишет BOM и шапку.
filePath: Полный путь к файлу лога.
version: Версия программы для шапки.
createdAt: Время создания файла (для шапки нового/пустого файла).
Returns: Статус операции.
Line: 40

## Method: mylogger::LogFile::LogFileStatus openDefault(std::string_view version, const LocalTime& createdAt);
Открывает файл лога в папке «Документы» текущего пользователя.
version: Версия программы для шапки.
createdAt: Время создания файла.
Returns: Статус операции.
Line: 46

## Method: mylogger::LogFile::LogFileStatus writeBlock(const LocalTime& timestamp, std::string_view textUtf8);
Записывает завершённый непустой блок и сбрасывает данные на диск.
timestamp: Временная метка блока.
textUtf8: Текст блока в UTF-8.
Returns: Статус операции.
Line: 52

## Method: mylogger::LogFile::LogFileStatus flush();
Сбрасывает буфер файла на диск.
Returns: Статус операции.
Line: 56

## Method: mylogger::LogFile::void close();
Закрывает файл (с предварительным сбросом буфера).
Line: 59

## Method: mylogger::LogFile::bool isOpen() const;
Проверяет, открыт ли файл.
Returns: true, если файл открыт.
Line: 63

## Field: mylogger::LogFile::std::ofstream m_stream;
Line: 66

## Field: mylogger::LogFile::std::string m_leadingSeparator;
Line: 67

