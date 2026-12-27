Файл: LogFile.h

# Перечисление: mylogger::LogFileStatus
Статус операции файлового писателя лога.
Стр: 15 - 23

## Элемент: mylogger::LogFileStatus::Success
Стр: 17

## Элемент: mylogger::LogFileStatus::AlreadyOpen
Стр: 18

## Элемент: mylogger::LogFileStatus::NotOpen
Стр: 19

## Элемент: mylogger::LogFileStatus::PathUnavailable
Стр: 20

## Элемент: mylogger::LogFileStatus::OpenFailed
Стр: 21

## Элемент: mylogger::LogFileStatus::WriteFailed
Стр: 22

# Класс: mylogger::LogFile
Файловый писатель лога в UTF-8 с BOM и CRLF.
Стр: 26 - 68

## Метод: mylogger::LogFile::LogFile() = default;
Стр: 29

## Метод: mylogger::LogFile::~LogFile();
Стр: 30

## Метод: mylogger::LogFile::LogFile(const LogFile&) = delete;
Стр: 32

## Метод: mylogger::LogFile::LogFile& operator=(const LogFile&) = delete;
Стр: 33

## Метод: mylogger::LogFile::LogFileStatus open(const std::wstring& filePath, std::string_view version, const LocalTime& createdAt);
Открывает файл в режиме дозаписи; для нового/пустого файла пишет BOM и шапку.
filePath: Полный путь к файлу лога.
version: Версия программы для шапки.
createdAt: Время создания файла (для шапки нового/пустого файла).
Возвращает: Статус операции.
Стр: 40

## Метод: mylogger::LogFile::LogFileStatus openDefault(std::string_view version, const LocalTime& createdAt);
Открывает файл лога в папке «Документы» текущего пользователя.
version: Версия программы для шапки.
createdAt: Время создания файла.
Возвращает: Статус операции.
Стр: 46

## Метод: mylogger::LogFile::LogFileStatus writeBlock(const LocalTime& timestamp, std::string_view textUtf8);
Записывает завершённый непустой блок и сбрасывает данные на диск.
timestamp: Временная метка блока.
textUtf8: Текст блока в UTF-8.
Возвращает: Статус операции.
Стр: 52

## Метод: mylogger::LogFile::LogFileStatus flush();
Сбрасывает буфер файла на диск.
Возвращает: Статус операции.
Стр: 56

## Метод: mylogger::LogFile::void close();
Закрывает файл (с предварительным сбросом буфера).
Стр: 59

## Метод: mylogger::LogFile::bool isOpen() const;
Проверяет, открыт ли файл.
Возвращает: true, если файл открыт.
Стр: 63

## Поле: mylogger::LogFile::std::ofstream m_stream;
Стр: 66

## Поле: mylogger::LogFile::std::string m_leadingSeparator;
Стр: 67

