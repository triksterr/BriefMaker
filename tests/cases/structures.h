// @file structures.h
// Тестовые структуры C++: namespace, шаблоны, enum, using, макросы.

#pragma once

#include <cstdint>

#define STRUCTURES_MACRO 42

typedef int LegacyInt;

using ModernInt = int;

namespace demo
{
/// @brief Константа в namespace.
constexpr int kGlobalConstant = 7;

/// @brief Свободная функция в namespace.
/// @param x Вход.
/// @return Результат.
int freeFunction(int x);

/// @brief Вложенный namespace.
namespace nested
{
/// @brief Функция вложенного namespace.
void nestedFunction();
}

/// @brief Анонимный namespace внутри demo.
namespace
{
/// @brief Функция анонимного namespace.
int hiddenFunction();

const int kHiddenConstant = 3;
}

/// @brief Базовый класс.
class Base
{
public:
    /// @brief Конструктор базового класса.
    Base();
    /// @brief Виртуальный деструктор.
    virtual ~Base();

    /// @brief Метод базового класса.
    virtual int value() const;

protected:
    int m_value = 0; ///< Значение базового класса.
};

/// @brief Шаблонный класс-контейнер.
/// @tparam T Тип элемента.
template <typename T>
class Box
{
public:
    /// @brief Добавляет элемент.
    /// @param item Элемент.
    void add(const T& item);

    /// @brief Возвращает количество элементов.
    /// @return Количество.
    std::size_t size() const;

private:
    std::size_t m_size = 0; ///< Количество элементов.
};

/// @brief Шаблонная функция.
/// @param value Значение.
/// @return То же значение.
template <typename T>
T identity(T value);

/// @brief Перечисление в стиле enum class.
enum class Color
{
    Red,   ///< Красный цвет.
    Green, ///< Зелёный цвет.
    Blue   ///< Синий цвет.
};

/// @brief Классическое перечисление.
enum LegacyMode
{
    Fast,  ///< Быстрый режим.
    Slow   ///< Медленный режим.
};

/// @brief Структура с полями.
struct Point
{
    int x = 0; ///< Координата X.
    int y = 0; ///< Координата Y.
};
}
