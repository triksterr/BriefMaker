Файл: LogPath.h

# Перечисление: mylogger::LogPathStatus
Статус получения полного пути к файлу лога.
Стр: 12 - 17

## Элемент: mylogger::LogPathStatus::Success
Стр: 14

## Элемент: mylogger::LogPathStatus::DocumentsUnavailable
Стр: 15

## Элемент: mylogger::LogPathStatus::UserNameUnavailable
Стр: 16

# Класс: mylogger::LogPathResult
Результат получения полного пути к файлу лога.
Стр: 20 - 32

## Поле: mylogger::LogPathResult::LogPathStatus status = LogPathStatus::Success;
Стр: 22

## Поле: mylogger::LogPathResult::std::wstring path;
Стр: 23

## Поле: mylogger::LogPathResult::unsigned long errorCode = 0;
Стр: 24

## Метод: mylogger::LogPathResult::bool isSuccess() const
Проверяет успешность получения пути.
Возвращает: true, если путь сформирован.
Стр: 28 - 31

# Функция: mylogger::std::wstring sanitizeUserName(std::wstring_view userName);
Санитизирует имя пользователя для использования в имени файла.
userName: Исходное имя пользователя.
Возвращает: Очищенное имя: запрещённые и управляющие символы заменены на `_`,
пробелы и точки по краям удалены; пустой результат заменяется на `user`.
Стр: 38

# Функция: mylogger::std::wstring makeLogFileName(std::wstring_view userName);
Формирует имя файла лога `<user>_keylog.txt`.
userName: Исходное имя пользователя (санитизируется внутри).
Возвращает: Имя файла без пути.
Стр: 43

# Функция: mylogger::LogPathResult buildLogPath(std::wstring_view documentsPath, std::wstring_view userName);
Формирует полный путь к файлу лога из папки и имени пользователя.
documentsPath: Путь к папке «Документы» (пустой — ошибка).
userName: Исходное имя пользователя.
Возвращает: Результат с полным путём либо статусом ошибки.
Стр: 49

# Функция: mylogger::LogPathResult getLogFilePath();
Получает полный путь к файлу лога в папке «Документы» текущего пользователя.
Возвращает: Результат с полным путём либо статусом ошибки.
Стр: 53

