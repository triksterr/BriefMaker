// @file LogFile.h
// Файловый писатель лога: дозапись UTF-8, BOM/шапка только при создании файла.

#pragma once

#include <fstream>
#include <string>
#include <string_view>

#include "LogFormatter.h"

namespace mylogger
{
/// @brief Статус операции файлового писателя лога.
enum class LogFileStatus
{
    Success,
    AlreadyOpen,
    NotOpen,
    PathUnavailable,
    OpenFailed,
    WriteFailed
};

/// @brief Файловый писатель лога в UTF-8 с BOM и CRLF.
class LogFile
{
public:
    LogFile() = default;
    ~LogFile();

    LogFile(const LogFile&) = delete;
    LogFile& operator=(const LogFile&) = delete;

    /// @brief Открывает файл в режиме дозаписи; для нового/пустого файла пишет BOM и шапку.
    /// @param filePath Полный путь к файлу лога.
    /// @param version Версия программы для шапки.
    /// @param createdAt Время создания файла (для шапки нового/пустого файла).
    /// @return Статус операции.
    LogFileStatus open(const std::wstring& filePath, std::string_view version, const LocalTime& createdAt);

    /// @brief Открывает файл лога в папке «Документы» текущего пользователя.
    /// @param version Версия программы для шапки.
    /// @param createdAt Время создания файла.
    /// @return Статус операции.
    LogFileStatus openDefault(std::string_view version, const LocalTime& createdAt);

    /// @brief Записывает завершённый непустой блок и сбрасывает данные на диск.
    /// @param timestamp Временная метка блока.
    /// @param textUtf8 Текст блока в UTF-8.
    /// @return Статус операции.
    LogFileStatus writeBlock(const LocalTime& timestamp, std::string_view textUtf8);

    /// @brief Сбрасывает буфер файла на диск.
    /// @return Статус операции.
    LogFileStatus flush();

    /// @brief Закрывает файл (с предварительным сбросом буфера).
    void close();

    /// @brief Проверяет, открыт ли файл.
    /// @return true, если файл открыт.
    bool isOpen() const;

private:
    std::ofstream m_stream;
    std::string m_leadingSeparator;
};
}
