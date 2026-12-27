// @file callback_scope.h
// Golden-кейс: CALLBACK-функции в классе, в namespace и на файловом уровне.

#pragma once

/// @brief Класс с CALLBACK-методом.
class CallbackClass
{
public:
    /// @brief Hook-процедура класса.
    static LRESULT CALLBACK hookProc(int code);
};

namespace winapi
{
/// @brief Свободная CALLBACK-функция в namespace.
LRESULT CALLBACK WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);
}

/// @brief Свободная CALLBACK-функция на файловом уровне.
LRESULT CALLBACK freeCallback(int code);
