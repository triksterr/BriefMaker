// @file LogFile.cpp
// Реализация файлового писателя лога.

#include "LogFile.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <string>
#include <system_error>

#include "LogFormatter.h"
#include "LogPath.h"

namespace mylogger
{
namespace
{
/// @brief Определяет разделитель перед первым блоком существующего файла.
/// @param filePath Путь к существующему непустому файлу.
/// @return Строка-разделитель (пустая, CRLF или два CRLF).
std::string determineLeadingSeparator(const std::filesystem::path& filePath)
{
    std::ifstream input(filePath, std::ios::binary | std::ios::ate);
    if (!input.is_open())
    {
        return std::string(kCrlf) + std::string(kCrlf);
    }

    const std::streamoff size = input.tellg();
    if (size <= 0)
    {
        return {};
    }

    const std::streamoff readSize = std::min<std::streamoff>(4, size);
    input.seekg(-readSize, std::ios::end);

    std::string tail(static_cast<size_t>(readSize), '\0');
    input.read(tail.data(), readSize);
    if (input.gcount() != readSize)
    {
        return std::string(kCrlf) + std::string(kCrlf);
    }

    const bool endsWithCrlfCrlf = tail.size() >= 4
        && tail.compare(tail.size() - 4, 4, "\r\n\r\n") == 0;
    if (endsWithCrlfCrlf)
    {
        return {};
    }

    const bool endsWithLfLf = tail.size() >= 2
        && tail[tail.size() - 1] == '\n'
        && tail[tail.size() - 2] == '\n';
    if (endsWithLfLf)
    {
        return {};
    }

    const bool endsWithNewLine = tail.back() == '\n';
    if (endsWithNewLine)
    {
        return std::string(kCrlf);
    }

    return std::string(kCrlf) + std::string(kCrlf);
}

/// @brief Проверяет, что файл содержит только UTF-8 BOM (3 байта).
/// @param filePath Путь к файлу (проверяется при размере 3 байта).
/// @return true, если содержимое файла — ровно BOM.
bool fileContainsOnlyBom(const std::filesystem::path& filePath)
{
    std::ifstream input(filePath, std::ios::binary);
    if (!input.is_open())
    {
        return false;
    }

    char bytes[3] = {};
    input.read(bytes, 3);
    if (input.gcount() != 3)
    {
        return false;
    }

    return std::string_view(bytes, 3) == kUtf8Bom;
}
}

LogFile::~LogFile()
{
    close();
}

LogFileStatus LogFile::open(const std::wstring& filePath, std::string_view version, const LocalTime& createdAt)
{
    if (m_stream.is_open())
    {
        return LogFileStatus::AlreadyOpen;
    }

    if (filePath.empty())
    {
        return LogFileStatus::OpenFailed;
    }

    const std::filesystem::path path(filePath);
    std::error_code error;
    const bool exists = std::filesystem::exists(path, error);
    if (error)
    {
        return LogFileStatus::OpenFailed;
    }

    uintmax_t fileSize = 0;
    if (exists)
    {
        fileSize = std::filesystem::file_size(path, error);
        if (error)
        {
            return LogFileStatus::OpenFailed;
        }
    }

    const bool existsAndHasOnlyBom = exists && fileSize == static_cast<uintmax_t>(kUtf8Bom.size())
        && fileContainsOnlyBom(path);
    const bool needsBom = !exists || fileSize == 0;
    const bool needsHeader = needsBom || existsAndHasOnlyBom;
    std::string leadingSeparator;
    if (!needsHeader)
    {
        leadingSeparator = determineLeadingSeparator(path);
    }

    m_stream.open(path, std::ios::out | std::ios::binary | std::ios::app);
    if (!m_stream.is_open())
    {
        return LogFileStatus::OpenFailed;
    }

    if (needsHeader)
    {
        const std::string header = formatHeader(version, createdAt);
        if (needsBom)
        {
            const std::string bom(kUtf8Bom);
            m_stream.write(bom.data(), static_cast<std::streamsize>(bom.size()));
        }
        m_stream.write(header.data(), static_cast<std::streamsize>(header.size()));
        if (!m_stream.good())
        {
            close();
            return LogFileStatus::WriteFailed;
        }

        m_stream.flush();
        if (!m_stream.good())
        {
            close();
            return LogFileStatus::WriteFailed;
        }
    }

    m_leadingSeparator = std::move(leadingSeparator);
    return LogFileStatus::Success;
}

LogFileStatus LogFile::openDefault(std::string_view version, const LocalTime& createdAt)
{
    const LogPathResult pathResult = getLogFilePath();
    if (!pathResult.isSuccess())
    {
        return LogFileStatus::PathUnavailable;
    }

    return open(pathResult.path, version, createdAt);
}

LogFileStatus LogFile::writeBlock(const LocalTime& timestamp, std::string_view textUtf8)
{
    if (!m_stream.is_open())
    {
        return LogFileStatus::NotOpen;
    }

    if (textUtf8.empty())
    {
        return LogFileStatus::Success;
    }

    const std::string block = formatBlock(timestamp, textUtf8);
    if (block.empty())
    {
        return LogFileStatus::Success;
    }

    if (!m_leadingSeparator.empty())
    {
        m_stream.write(m_leadingSeparator.data(), static_cast<std::streamsize>(m_leadingSeparator.size()));
        if (!m_stream.good())
        {
            return LogFileStatus::WriteFailed;
        }
        m_leadingSeparator.clear();
    }

    m_stream.write(block.data(), static_cast<std::streamsize>(block.size()));
    if (!m_stream.good())
    {
        return LogFileStatus::WriteFailed;
    }

    m_stream.flush();
    if (!m_stream.good())
    {
        return LogFileStatus::WriteFailed;
    }

    return LogFileStatus::Success;
}

LogFileStatus LogFile::flush()
{
    if (!m_stream.is_open())
    {
        return LogFileStatus::NotOpen;
    }

    m_stream.flush();
    return m_stream.good() ? LogFileStatus::Success : LogFileStatus::WriteFailed;
}

void LogFile::close()
{
    if (m_stream.is_open())
    {
        m_stream.flush();
        m_stream.close();
    }
    m_leadingSeparator.clear();
}

bool LogFile::isOpen() const
{
    return m_stream.is_open();
}
}
