File: LogFile.cpp

# Function: mylogger::std::string determineLeadingSeparator(const std::filesystem::path& filePath)
Определяет разделитель перед первым блоком существующего файла.
filePath: Путь к существующему непустому файлу.
Returns: Строка-разделитель (пустая, CRLF или два CRLF).
Lines: 22 - 68

# Function: mylogger::bool fileContainsOnlyBom(const std::filesystem::path& filePath)
Проверяет, что файл содержит только UTF-8 BOM (3 байта).
filePath: Путь к файлу (проверяется при размере 3 байта).
Returns: true, если содержимое файла — ровно BOM.
Lines: 73 - 89

## Method: mylogger::LogFile::~LogFile()
Lines: 92 - 95

## Method: mylogger::LogFileStatus LogFile::open(const std::wstring& filePath, std::string_view version, const LocalTime& createdAt)
Lines: 97 - 168

## Method: mylogger::LogFileStatus LogFile::openDefault(std::string_view version, const LocalTime& createdAt)
Lines: 170 - 179

## Method: mylogger::LogFileStatus LogFile::writeBlock(const LocalTime& timestamp, std::string_view textUtf8)
Lines: 181 - 222

## Method: mylogger::LogFileStatus LogFile::flush()
Lines: 224 - 233

## Method: mylogger::void LogFile::close()
Lines: 235 - 243

## Method: mylogger::bool LogFile::isOpen() const
Lines: 245 - 248

