// @file callback_scope.cpp
// Golden-кейс: определения CALLBACK-функций вне класса.

#include "callback_scope.h"

LRESULT CALLBACK CallbackClass::hookProc(int code)
{
    return code;
}

LRESULT CALLBACK winapi::WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    (void)hwnd;
    (void)message;
    (void)wParam;
    (void)lParam;
    return 0;
}

LRESULT CALLBACK freeCallback(int code)
{
    return code;
}
