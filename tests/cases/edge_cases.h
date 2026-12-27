// @file edge_cases.h
// Граничные случаи: однострочные конструкции, пустые комментарии, многострочный template.

#pragma once

//! Doxygen-комментарий в стиле //! перед функцией.
void bangStyleFunction();

/// @brief Документация однострочного перечисления.
enum class OneLineEnum { A, B };

/// @brief Документация однострочной структуры.
struct OneLineStruct { int x = 0; };

/// @brief Документация первого из объявлений на одной строке.
int firstLineVar = 1; int secondLineVar = 2;

/**/
int afterEmptyBlockComment();

/// @brief Документация шаблонного класса с многострочными параметрами.
/// @tparam T Тип элемента.
template <
    typename T>
class MultiLineTemplate
{
public:
    T value = {};
};

namespace winapi
{
//! Обработчик окна в namespace (WinAPI-паттерн CALLBACK).
LRESULT CALLBACK WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);
}
