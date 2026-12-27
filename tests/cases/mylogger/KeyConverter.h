// @file KeyConverter.h
// Преобразование сырых событий клавиатуры/мыши в печатаемый текст и разделители.

#pragma once

#include <cstdint>

#include "LogWriter.h"

namespace mylogger
{
/// @brief Битовые флаги зажатых модификаторов в WriterEvent::modifiers.
namespace KeyModifier
{
/// @brief Зажат Shift.
inline constexpr std::uint32_t kShift = 1u << 0;
/// @brief Зажат Ctrl.
inline constexpr std::uint32_t kCtrl = 1u << 1;
/// @brief Зажат Alt.
inline constexpr std::uint32_t kAlt = 1u << 2;
/// @brief Зажат Win.
inline constexpr std::uint32_t kWin = 1u << 3;
/// @brief Маска всех модификаторов.
inline constexpr std::uint32_t kMask = kShift | kCtrl | kAlt | kWin;
}

/// @brief Битовые флаги переключателей (CapsLock/NumLock/ScrollLock) в WriterEvent::toggles.
namespace KeyToggle
{
/// @brief Включён CapsLock.
inline constexpr std::uint32_t kCapsLock = 1u << 0;
/// @brief Включён NumLock.
inline constexpr std::uint32_t kNumLock = 1u << 1;
/// @brief Включён ScrollLock.
inline constexpr std::uint32_t kScrollLock = 1u << 2;
}

/// @brief Класс сырого события клавиатуры/мыши после чистой классификации.
enum class KeyClass
{
    Ignore,     ///< Событие игнорируется (служебная клавиша, модификатор, комбинация).
    Enter,      ///< Клавиша Enter (перевод строки).
    Tab,        ///< Клавиша Tab (табуляция).
    Separator,  ///< Разделитель: клавиши навигации или клик мыши (перевод строки).
    Backspace,  ///< Инъектированный Backspace свитчера раскладки (удаление символа).
    Printable   ///< Кандидат на печатаемый символ (уточняется через ToUnicodeEx).
};

/// @brief Классифицирует сырое событие без обращения к WinAPI.
/// @param event Сырое событие клавиатуры/мыши.
/// @return Класс события (Ignore/Enter/Tab/Separator/Printable).
KeyClass classifyKey(const WriterEvent& event);

/// @brief Конвертер сырых событий в текст/действия WriterCore.
/// @note Для печатаемых символов использует ToUnicodeEx с переданными HKL и состоянием.
class KeyConverter
{
public:
    /// @brief Преобразует сырое событие клавиатуры/мыши в действие/текст.
    /// @param event Сырое событие.
    /// @return Действие и (для KeyAction::Text) распознанный печатаемый текст.
    KeyTranslation translate(const WriterEvent& event) const;
};
}
