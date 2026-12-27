File: LogPath.h

# Enum: mylogger::LogPathStatus
Статус получения полного пути к файлу лога.
Lines: 12 - 17

## Enumerator: mylogger::LogPathStatus::Success
Line: 14

## Enumerator: mylogger::LogPathStatus::DocumentsUnavailable
Line: 15

## Enumerator: mylogger::LogPathStatus::UserNameUnavailable
Line: 16

# Class: mylogger::LogPathResult
Результат получения полного пути к файлу лога.
Lines: 20 - 32

## Field: mylogger::LogPathResult::LogPathStatus status = LogPathStatus::Success;
Line: 22

## Field: mylogger::LogPathResult::std::wstring path;
Line: 23

## Field: mylogger::LogPathResult::unsigned long errorCode = 0;
Line: 24

## Method: mylogger::LogPathResult::bool isSuccess() const
Проверяет успешность получения пути.
Returns: true, если путь сформирован.
Lines: 28 - 31

# Function: mylogger::std::wstring sanitizeUserName(std::wstring_view userName);
Санитизирует имя пользователя для использования в имени файла.
userName: Исходное имя пользователя.
Returns: Очищенное имя: запрещённые и управляющие символы заменены на `_`,
пробелы и точки по краям удалены; пустой результат заменяется на `user`.
Line: 38

# Function: mylogger::std::wstring makeLogFileName(std::wstring_view userName);
Формирует имя файла лога `<user>_keylog.txt`.
userName: Исходное имя пользователя (санитизируется внутри).
Returns: Имя файла без пути.
Line: 43

# Function: mylogger::LogPathResult buildLogPath(std::wstring_view documentsPath, std::wstring_view userName);
Формирует полный путь к файлу лога из папки и имени пользователя.
documentsPath: Путь к папке «Документы» (пустой — ошибка).
userName: Исходное имя пользователя.
Returns: Результат с полным путём либо статусом ошибки.
Line: 49

# Function: mylogger::LogPathResult getLogFilePath();
Получает полный путь к файлу лога в папке «Документы» текущего пользователя.
Returns: Результат с полным путём либо статусом ошибки.
Line: 53

