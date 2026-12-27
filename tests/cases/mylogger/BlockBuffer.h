// @file BlockBuffer.h
// Буфер текста текущего блока ввода.

#pragma once

#include <string>

namespace mylogger
{
/// @brief Буфер текста текущего блока ввода.
/// @note Хранит текст в UTF-16; перевод строки — `\n`, табуляция — `\t`.
///       Физические Backspace/Del игнорируются; removeLastChar применяется для
///       исправлений автоматического переключения раскладки (Caramba Switcher и т.п.).
class BlockBuffer
{
public:
    /// @brief Добавляет один Unicode-символ (UTF-16 code unit) в конец блока.
    /// @param ch Символ для добавления.
    void append(wchar_t ch);

    /// @brief Добавляет строку символов в конец блока.
    /// @param text Строка UTF-16 для добавления.
    void append(const std::wstring& text);

    /// @brief Добавляет перевод строки (клавиша Enter).
    void appendNewLine();

    /// @brief Добавляет символ табуляции (клавиша Tab).
    void appendTab();

    /// @brief Удаляет последний Unicode-символ (с учётом суррогатной пары) из конца буфера.
    /// @return true, если символ удалён; false, если буфер пуст.
    bool removeLastChar();

    /// @brief Очищает буфер.
    void clear();

    /// @brief Проверяет, пуст ли буфер.
    /// @return true, если буфер не содержит символов.
    bool isEmpty() const;

    /// @brief Возвращает накопленный текст блока.
    /// @return Текст блока в UTF-16.
    const std::wstring& getText() const;

private:
    std::wstring m_text;
};
}
