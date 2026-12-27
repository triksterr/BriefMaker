// @file comments.cpp
// Реализация тестовых функций и методов.

#include "comments.h"

/*!
 * @brief Qt-стиль Doxygen-комментария перед функцией.
 * @param x Параметр.
 * @return Результат.
 */
int qtStyleFunction(int x)
{
    // Внутренний комментарий в теле не должен привязываться к следующей сущности.
    return x + 1;
} // Хвостовой комментарий к определению функции.

/// @brief Определение метода вне класса.
void CommentedClass::multilineSlashComment()
{
}

// Первая строка обычного комментария.
// Вторая строка обычного комментария.
int plainMultilineFunction()
{
    return 0;
} // Конец функции.

/// @brief Однострочная функция с телом.
void oneLineFunction() { return; } // Короткий инлайн.

#define MAX_VALUE 100 // Инлайн-комментарий к макросу (не попадает в бриф).

/// @brief Макрос с комментарием сверху.
#define MIN_VALUE 1

namespace
{
/// @brief Функция в анонимном namespace.
void anonymousHelper()
{
}

/* Обычный комментарий в анонимном namespace.
   Вторая строка. */
int anonymousValue = 0;
}
