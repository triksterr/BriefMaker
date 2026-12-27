// @file ctor_initializers.h
// Тестовые конструкторы со списками инициализации, = default, = delete, override, noexcept.

#pragma once

#include <functional>

namespace app
{
/// @brief Базовый интерфейс сервиса.
class BaseService
{
public:
    /// @brief Виртуальный деструктор.
    virtual ~BaseService() = default;

    /// @brief Вычисляет значение.
    /// @return Результат.
    virtual int compute() const noexcept = 0;
};

/// @brief Сервис с конструктором и списком инициализации.
class Service : public BaseService
{
public:
    /// @brief Конструктор со списком инициализации.
    /// @param value Значение.
    /// @param flag Флаг.
    Service(int value, bool flag);

    /// @brief Конструктор по умолчанию.
    Service() = default;

    /// @brief Копирующий конструктор удалён.
    Service(const Service&) = delete;

    /// @brief Оператор присваивания удалён.
    Service& operator=(const Service&) = delete;

    /// @brief Вычисляет значение.
    /// @return Результат.
    int compute() const noexcept override;

private:
    int m_value = 0;   ///< Значение.
    bool m_flag = false; ///< Флаг.
};

/// @brief Класс с лямбда-инициализатором в конструкторе.
class CallbackHolder
{
public:
    /// @brief Конструктор с лямбдой в списке инициализации.
    /// @param seed Начальное значение.
    explicit CallbackHolder(int seed);

private:
    int m_seed = 0;                          ///< Начальное значение.
    std::function<void(int)> m_callback;     ///< Колбэк.
};
}
