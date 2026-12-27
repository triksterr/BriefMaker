// @file KeyboardHook.h
// Низкоуровневый хук клавиатуры и чистый трекер состояния модификаторов/тоглов.

#pragma once

#include <cstdint>

#include "KeyConverter.h"
#include "LogWriter.h"
#include "PasswordGuard.h"

namespace mylogger
{
/// @brief Возвращает актуальную маску зажатых модификаторов из состояния ОС (GetAsyncKeyState).
/// @return Маска KeyModifier.
std::uint32_t getSystemModifiers() noexcept;

/// @brief Чистый трекер состояния модификаторов и переключателей клавиатуры.
class KeyboardStateTracker
{
public:
    /// @brief Конструктор с начальными состояниями переключателей.
    /// @param capsLock Начальное состояние CapsLock.
    /// @param numLock Начальное состояние NumLock.
    /// @param scrollLock Начальное состояние ScrollLock.
    explicit KeyboardStateTracker(bool capsLock = false, bool numLock = false, bool scrollLock = false) noexcept;

    /// @brief Обновляет состояние по событию клавиши.
    /// @param vkCode Виртуальный код клавиши.
    /// @param isKeyDown true — нажатие, false — отпускание.
    void update(std::uint32_t vkCode, bool isKeyDown) noexcept;

    /// @brief Возвращает битовую маску зажатых модификаторов (KeyModifier).
    /// @return Маска модификаторов.
    std::uint32_t modifiers() const noexcept;

    /// @brief Возвращает битовую маску переключателей (KeyToggle).
    /// @return Маска переключателей.
    std::uint32_t toggles() const noexcept;

private:
    bool m_leftShift = false;      ///< Зажат левый Shift.
    bool m_rightShift = false;     ///< Зажат правый Shift.
    bool m_genericShift = false;   ///< Зажат обобщённый Shift.
    bool m_leftCtrl = false;       ///< Зажат левый Ctrl.
    bool m_rightCtrl = false;      ///< Зажат правый Ctrl.
    bool m_genericCtrl = false;    ///< Зажат обобщённый Ctrl.
    bool m_leftAlt = false;        ///< Зажат левый Alt.
    bool m_rightAlt = false;       ///< Зажат правый Alt.
    bool m_genericAlt = false;     ///< Зажат обобщённый Alt.
    bool m_leftWin = false;        ///< Зажат левый Win.
    bool m_rightWin = false;       ///< Зажат правый Win.
    bool m_capsLock = false;       ///< Включён CapsLock.
    bool m_numLock = false;        ///< Включён NumLock.
    bool m_scrollLock = false;     ///< Включён ScrollLock.
    bool m_capsDown = false;       ///< Клавиша CapsLock удерживается.
    bool m_numDown = false;        ///< Клавиша NumLock удерживается.
    bool m_scrollDown = false;     ///< Клавиша ScrollLock удерживается.
};

/// @brief Глобальный низкоуровневый хук клавиатуры (WH_KEYBOARD_LL).
class KeyboardHook
{
public:
    KeyboardHook() = default;
    ~KeyboardHook();

    KeyboardHook(const KeyboardHook&) = delete;
    KeyboardHook& operator=(const KeyboardHook&) = delete;

    /// @brief Устанавливает хук клавиатуры.
    /// @param writer Поток-писатель, получающий POD-события.
    /// @param passwordGuard Защита секретов (может быть nullptr — без проверки парольных полей).
    /// @return true при успешной установке хука.
    bool start(LogWriter& writer, const PasswordGuard* passwordGuard = nullptr);

    /// @brief Снимает хук (идемпотентно).
    void stop();

    /// @brief Проверяет, установлен ли хук.
    /// @return true, если хук установлен.
    bool isInstalled() const noexcept;

    /// @brief Возвращает текущее состояние клавиатуры (для хука мыши/тестов).
    /// @return Константная ссылка на трекер состояния.
    const KeyboardStateTracker& state() const noexcept;

private:
    /// @brief Статический колбэк низкоуровневого хука клавиатуры.
    /// @param nCode Код хука.
    /// @param wParam Тип события (WM_KEYDOWN/WM_KEYUP и т.п.).
    /// @param lParam Указатель на KBDLLHOOKSTRUCT.
    /// @return Результат CallNextHookEx.
    static LRESULT CALLBACK hookProc(int nCode, WPARAM wParam, LPARAM lParam);

    /// @brief Обрабатывает событие клавиатуры без аллокаций и блокировок.
    /// @param wParam Тип события.
    /// @param data Данные KBDLLHOOKSTRUCT.
    void handleKeyEvent(WPARAM wParam, const KBDLLHOOKSTRUCT& data) noexcept;

    LogWriter* m_writer = nullptr;                  ///< Поток-писатель (не владеет).
    const PasswordGuard* m_passwordGuard = nullptr; ///< Защита секретов (не владеет).
    HHOOK m_hook = nullptr;                         ///< Хэндл установленного хука.
    KeyboardStateTracker m_state;           ///< Состояние модификаторов/тоглов.
};
}
