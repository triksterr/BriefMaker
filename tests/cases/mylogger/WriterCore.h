// @file WriterCore.h
// Чистая логика формирования блоков лога (таймер 5 с, Enter/Tab, разделители, буфер обмена).

#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

#include "BlockBuffer.h"
#include "LogFormatter.h"

namespace mylogger
{
/// @brief Завершённый блок лога для записи в файл.
struct WriterBlock
{
    LocalTime timestamp;
    std::string textUtf8;
};

/// @brief Чистая логика блоков писателя без WinAPI и реального времени.
/// @note Время монотонное (мс) и локальное время передаются извне — удобно для тестов.
class WriterCore
{
public:
    /// @brief Конструктор с настраиваемым таймаутом простоя.
    /// @param idleTimeoutMs Таймаут завершения текстового блока, мс (по умолчанию 5000).
    explicit WriterCore(std::uint64_t idleTimeoutMs = 5000);

    /// @brief Добавляет печатаемый текст (событие с данными).
    /// @param text Текст в UTF-16.
    /// @param wallTime Локальное время события (для метки нового блока).
    /// @param monotonicMs Монотонное время события, мс.
    void onText(std::wstring_view text, const LocalTime& wallTime, std::uint64_t monotonicMs);

    /// @brief Добавляет перевод строки (клавиша Enter, событие с данными).
    /// @note Не открывает блок и игнорируется при неактивном/пустом блоке;
    ///       подряд идущие переводы строк схлопываются в один.
    void onEnter(const LocalTime& wallTime, std::uint64_t monotonicMs);

    /// @brief Добавляет табуляцию (клавиша Tab, событие с данными).
    void onTab(const LocalTime& wallTime, std::uint64_t monotonicMs);

    /// @brief Добавляет разделитель (навигационная клавиша/клик мыши).
    /// @note Учитывается только при активном непустом блоке; серия разделителей
    ///       и переводов строк схлопывается в один; сбрасывает таймер 5 секунд.
    void onSeparator(const LocalTime& wallTime, std::uint64_t monotonicMs);

    /// @brief Удаляет последний символ активного блока (исправление свитчера раскладки).
    /// @param monotonicMs Монотонное время события, мс.
    /// @note При отсутствии активного блока или пустом буфере игнорируется.
    void onBackspace(std::uint64_t monotonicMs);

    /// @brief Добавляет блок буфера обмена (непустой текст).
    /// @note Текущий текстовый блок принудительно закрывается; блок буфера всегда отдельный.
    void onClipboard(std::wstring_view text, const LocalTime& wallTime, std::uint64_t monotonicMs);

    /// @brief Проверяет таймаут активного блока (вызывается по таймеру).
    void onTick(std::uint64_t monotonicMs);

    /// @brief Принудительно закрывает активный текстовый блок (открытие лога/остановка).
    void flushActiveBlock();

    /// @brief Забирает завершённые блоки и очищает внутренний список.
    /// @return Завершённые блоки в хронологическом порядке.
    std::vector<WriterBlock> takeCompletedBlocks();

    /// @brief Проверяет, открыт ли активный текстовый блок.
    bool hasActiveBlock() const noexcept;

    /// @brief Возвращает таймаут простоя активного блока.
    std::uint64_t idleTimeoutMs() const noexcept;

private:
    void expireIfNeeded(std::uint64_t monotonicMs);
    void beginOrContinueBlock(const LocalTime& wallTime, std::uint64_t monotonicMs);
    void appendLineBreak(std::uint64_t monotonicMs);

    std::uint64_t m_idleTimeoutMs = 5000;
    bool m_isBlockOpen = false;
    LocalTime m_blockStartTime;
    std::uint64_t m_lastDataMs = 0;
    BlockBuffer m_buffer;
    std::vector<WriterBlock> m_completed;
};
}
