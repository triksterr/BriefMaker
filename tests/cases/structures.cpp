// @file structures.cpp
// Реализации сущностей из structures.h.

#include "structures.h"

namespace demo
{
/// @brief Реализация свободной функции.
int freeFunction(int x)
{
    return x * 2;
}

namespace
{
/// @brief Скрытая функция.
int hiddenFunction()
{
    return kHiddenConstant;
}
}

Base::Base()
{
}

Base::~Base()
{
}

int Base::value() const
{
    return m_value;
}

template <typename T>
void Box<T>::add(const T& item)
{
    (void)item;
    ++m_size;
}

template <typename T>
std::size_t Box<T>::size() const
{
    return m_size;
}

template <typename T>
T identity(T value)
{
    return value;
}
}
