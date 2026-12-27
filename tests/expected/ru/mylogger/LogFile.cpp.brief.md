Файл: LogFile.cpp

# Функция: mylogger::std::string determineLeadingSeparator(const std::filesystem::path& filePath)
Определяет разделитель перед первым блоком существующего файла.
filePath: Путь к существующему непустому файлу.
Возвращает: Строка-разделитель (пустая, CRLF или два CRLF).
Стр: 22 - 68

# Функция: mylogger::bool fileContainsOnlyBom(const std::filesystem::path& filePath)
Проверяет, что файл содержит только UTF-8 BOM (3 байта).
filePath: Путь к файлу (проверяется при размере 3 байта).
Возвращает: true, если содержимое файла — ровно BOM.
Стр: 73 - 89

## Метод: mylogger::LogFile::~LogFile()
Стр: 92 - 95

## Метод: mylogger::LogFileStatus LogFile::open(const std::wstring& filePath, std::string_view version, const LocalTime& createdAt)
Стр: 97 - 168

## Метод: mylogger::LogFileStatus LogFile::openDefault(std::string_view version, const LocalTime& createdAt)
Стр: 170 - 179

## Метод: mylogger::LogFileStatus LogFile::writeBlock(const LocalTime& timestamp, std::string_view textUtf8)
Стр: 181 - 222

## Метод: mylogger::LogFileStatus LogFile::flush()
Стр: 224 - 233

## Метод: mylogger::void LogFile::close()
Стр: 235 - 243

## Метод: mylogger::bool LogFile::isOpen() const
Стр: 245 - 248

