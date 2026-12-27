// @file LogPath.h
// Формирование пути к файлу лога в папке «Документы» пользователя.

#pragma once

#include <string>
#include <string_view>

namespace mylogger
{
/// @brief Статус получения полного пути к файлу лога.
enum class LogPathStatus
{
    Success,
    DocumentsUnavailable,
    UserNameUnavailable
};

/// @brief Результат получения полного пути к файлу лога.
struct LogPathResult
{
    LogPathStatus status = LogPathStatus::Success;
    std::wstring path;
    unsigned long errorCode = 0;

    /// @brief Проверяет успешность получения пути.
    /// @return true, если путь сформирован.
    bool isSuccess() const
    {
        return status == LogPathStatus::Success;
    }
};

/// @brief Санитизирует имя пользователя для использования в имени файла.
/// @param userName Исходное имя пользователя.
/// @return Очищенное имя: запрещённые и управляющие символы заменены на `_`,
///         пробелы и точки по краям удалены; пустой результат заменяется на `user`.
std::wstring sanitizeUserName(std::wstring_view userName);

/// @brief Формирует имя файла лога `<user>_keylog.txt`.
/// @param userName Исходное имя пользователя (санитизируется внутри).
/// @return Имя файла без пути.
std::wstring makeLogFileName(std::wstring_view userName);

/// @brief Формирует полный путь к файлу лога из папки и имени пользователя.
/// @param documentsPath Путь к папке «Документы» (пустой — ошибка).
/// @param userName Исходное имя пользователя.
/// @return Результат с полным путём либо статусом ошибки.
LogPathResult buildLogPath(std::wstring_view documentsPath, std::wstring_view userName);

/// @brief Получает полный путь к файлу лога в папке «Документы» текущего пользователя.
/// @return Результат с полным путём либо статусом ошибки.
LogPathResult getLogFilePath();
}
