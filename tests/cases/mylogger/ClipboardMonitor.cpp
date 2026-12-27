// @file ClipboardMonitor.cpp
// Реализация чтения буфера обмена, форматирования файлов и дедупликации.

#include "ClipboardMonitor.h"

#include <cstring>

#include <shellapi.h>

#include "LogFormatter.h"

namespace mylogger
{
namespace
{
/// @brief RAII-обёртка открытия буфера обмена с повтором при занятости.
class ClipboardScope
{
public:
    /// @brief Пытается открыть буфер обмена (до 5 попыток с короткой паузой).
    /// @param owner Окно-владелец (может быть nullptr).
    explicit ClipboardScope(HWND owner)
    {
        constexpr int kMaxAttempts = 5;
        for (int attempt = 0; attempt < kMaxAttempts && !m_isOpen; ++attempt)
        {
            m_isOpen = OpenClipboard(owner) != FALSE;
            if (!m_isOpen && attempt + 1 < kMaxAttempts)
            {
                Sleep(1);
            }
        }
    }

    /// @brief Закрывает буфер обмена, если он был открыт.
    ~ClipboardScope()
    {
        if (m_isOpen)
        {
            CloseClipboard();
        }
    }

    ClipboardScope(const ClipboardScope&) = delete;
    ClipboardScope& operator=(const ClipboardScope&) = delete;

    /// @brief Проверяет, открыт ли буфер обмена.
    /// @return true, если OpenClipboard succeeded.
    bool isOpen() const noexcept
    {
        return m_isOpen;
    }

private:
    bool m_isOpen = false;  ///< Признак открытого буфера обмена.
};

/// @brief Читает CF_UNICODETEXT из открытого буфера обмена.
/// @return Текст UTF-16 либо пустая строка.
std::wstring readUnicodeClipboardText()
{
    const HANDLE data = GetClipboardData(CF_UNICODETEXT);
    if (data == nullptr)
    {
        return {};
    }

    const wchar_t* locked = static_cast<const wchar_t*>(GlobalLock(data));
    if (locked == nullptr)
    {
        return {};
    }

    std::wstring text(locked);
    GlobalUnlock(data);
    return text;
}

/// @brief Читает CF_HDROP и формирует строки `[file] <полный путь>`.
/// @return Текст блока файлов либо пустая строка.
std::wstring readFileDropClipboardText()
{
    const HDROP drop = static_cast<HDROP>(GetClipboardData(CF_HDROP));
    if (drop == nullptr)
    {
        return {};
    }

    const UINT count = DragQueryFileW(drop, 0xFFFFFFFFu, nullptr, 0);
    std::vector<std::wstring> paths;
    paths.reserve(static_cast<size_t>(count));

    for (UINT i = 0; i < count; ++i)
    {
        const UINT length = DragQueryFileW(drop, i, nullptr, 0);
        if (length == 0)
        {
            continue;
        }

        std::wstring path(static_cast<size_t>(length) + 1, L'\0');
        const UINT copied = DragQueryFileW(drop, i, &path[0], length + 1);
        if (copied == 0)
        {
            continue;
        }
        path.resize(static_cast<size_t>(copied));
        paths.push_back(std::move(path));
    }

    return formatClipboardFileList(paths);
}

/// @brief Читает CF_TEXT (ANSI) из открытого буфера обмена.
/// @return Текст UTF-16 либо пустая строка.
std::wstring readAnsiClipboardText()
{
    const HANDLE data = GetClipboardData(CF_TEXT);
    if (data == nullptr)
    {
        return {};
    }

    const char* locked = static_cast<const char*>(GlobalLock(data));
    if (locked == nullptr)
    {
        return {};
    }

    std::string text(locked);
    GlobalUnlock(data);
    return decodeClipboardAnsiText(text);
}

/// @brief Проверяет форматы исключения буфера (вызывать при открытом буфере обмена).
/// @return true, если содержимое нужно исключить из логирования.
bool isClipboardExcludedFromMonitoring()
{
    const UINT excludeFormat = RegisterClipboardFormatW(L"ExcludeClipboardContentFromMonitorProcessing");
    if (excludeFormat != 0 && IsClipboardFormatAvailable(excludeFormat))
    {
        return true;
    }

    const UINT canIncludeFormat = RegisterClipboardFormatW(L"CanIncludeInClipboardHistory");
    if (canIncludeFormat == 0 || !IsClipboardFormatAvailable(canIncludeFormat))
    {
        return false;
    }

    const HANDLE data = GetClipboardData(canIncludeFormat);
    if (data == nullptr)
    {
        return false;
    }

    const void* locked = GlobalLock(data);
    if (locked == nullptr)
    {
        return false;
    }

    bool excluded = false;
    if (GlobalSize(data) >= sizeof(std::uint32_t))
    {
        std::uint32_t value = 0;
        std::memcpy(&value, locked, sizeof(value));
        excluded = isClipboardExcludedByHistoryFlag(value);
    }
    GlobalUnlock(data);
    return excluded;
}
}

std::wstring normalizeClipboardLineEndings(std::wstring_view text)
{
    std::wstring result;
    result.reserve(text.size() + text.size() / 16);

    for (size_t i = 0; i < text.size(); ++i)
    {
        const wchar_t ch = text[i];
        if (ch == L'\r')
        {
            if (i + 1 < text.size() && text[i + 1] == L'\n')
            {
                ++i;
            }
            result += L"\r\n";
        }
        else if (ch == L'\n')
        {
            result += L"\r\n";
        }
        else
        {
            result.push_back(ch);
        }
    }

    return result;
}

std::wstring formatClipboardFileList(const std::vector<std::wstring>& filePaths)
{
    std::wstring result;
    for (const std::wstring& path : filePaths)
    {
        if (path.empty())
        {
            continue;
        }
        if (!result.empty())
        {
            result += L"\r\n";
        }
        result += L"[file] ";
        result += path;
    }
    return result;
}

std::wstring decodeClipboardAnsiText(std::string_view text)
{
    if (text.empty())
    {
        return {};
    }

    const int length = static_cast<int>(text.size());
    const int required = MultiByteToWideChar(CP_ACP, 0, text.data(), length, nullptr, 0);
    if (required <= 0)
    {
        return {};
    }

    std::wstring result(static_cast<size_t>(required), L'\0');
    const int written = MultiByteToWideChar(CP_ACP, 0, text.data(), length, &result[0], required);
    if (written <= 0)
    {
        return {};
    }

    result.resize(static_cast<size_t>(written));
    return result;
}

bool isClipboardExcludedByHistoryFlag(std::uint32_t value) noexcept
{
    return value == 0;
}

ClipboardDeduplicator::ClipboardDeduplicator(std::size_t maxEntries)
    : m_maxEntries(maxEntries)
{
}

bool ClipboardDeduplicator::contains(std::wstring_view text) const
{
    const std::wstring normalized = normalizeClipboardLineEndings(text);
    if (normalized.empty())
    {
        return false;
    }

    for (const std::wstring& recent : m_recent)
    {
        if (recent == normalized)
        {
            return true;
        }
    }
    return false;
}

void ClipboardDeduplicator::remember(std::wstring_view text)
{
    if (m_maxEntries == 0)
    {
        return;
    }

    std::wstring normalized = normalizeClipboardLineEndings(text);
    if (normalized.empty())
    {
        return;
    }

    if (m_recent.size() >= m_maxEntries)
    {
        m_recent.pop_front();
    }
    m_recent.push_back(std::move(normalized));
}

void ClipboardDeduplicator::clear()
{
    m_recent.clear();
}

std::size_t ClipboardDeduplicator::size() const noexcept
{
    return m_recent.size();
}

ClipboardMonitor::ClipboardMonitor(
    LogWriter& writer,
    std::size_t maxEntries,
    bool secretProtectionEnabled)
    : m_writer(writer)
    , m_secretProtectionEnabled(secretProtectionEnabled)
    , m_dedup(maxEntries)
{
}

ClipboardMonitor::~ClipboardMonitor()
{
    stop();
}

bool ClipboardMonitor::start(HWND window)
{
    if (m_isListening || window == nullptr)
    {
        return false;
    }

    if (!AddClipboardFormatListener(window))
    {
        return false;
    }

    m_window = window;
    m_isListening = true;
    return true;
}

void ClipboardMonitor::stop()
{
    if (m_isListening && m_window != nullptr)
    {
        RemoveClipboardFormatListener(m_window);
    }
    m_isListening = false;
    m_window = nullptr;
}

bool ClipboardMonitor::isListening() const noexcept
{
    return m_isListening;
}

bool ClipboardMonitor::handleClipboardUpdate()
{
    if (!m_isListening)
    {
        return false;
    }
    return processClipboardChange();
}

bool ClipboardMonitor::processClipboardChange()
{
    ClipboardScope clipboard(m_window);
    if (!clipboard.isOpen())
    {
        return false;
    }

    if (m_secretProtectionEnabled && isClipboardExcludedFromMonitoring())
    {
        return false;
    }

    std::wstring text;
    if (IsClipboardFormatAvailable(CF_UNICODETEXT))
    {
        text = readUnicodeClipboardText();
    }
    if (text.empty() && IsClipboardFormatAvailable(CF_HDROP))
    {
        text = readFileDropClipboardText();
    }
    if (text.empty() && IsClipboardFormatAvailable(CF_TEXT))
    {
        text = readAnsiClipboardText();
    }

    text = normalizeClipboardLineEndings(text);
    if (text.empty())
    {
        return false;
    }

    if (m_dedup.contains(text))
    {
        return false;
    }

    const bool isPosted = m_writer.postClipboard(
        text,
        getCurrentLocalTime(),
        static_cast<std::uint64_t>(GetTickCount64()));
    if (isPosted)
    {
        m_dedup.remember(text);
    }
    return isPosted;
}
}
