// @file EventQueue.h
// Неблокирующая SPSC-очередь для POD-событий от UI-потока к потоку-писателю.

#pragma once

#include <array>
#include <atomic>
#include <cstddef>
#include <type_traits>

namespace mylogger
{
/// @brief Неблокирующая очередь «один производитель — один потребитель».
/// @tparam T Тип события (тривиально копируемый, по умолчанию конструируемый).
/// @tparam Capacity Ёмкость очереди (степень двойки, не меньше 2).
/// @note При переполнении новое событие отбрасывается и увеличивается счётчик потерь;
///       блокировок и динамических аллокаций в tryPush/tryPop нет.
template <typename T, size_t Capacity>
class SpscQueue
{
    static_assert(std::is_trivially_copyable<T>::value, "EventQueue requires trivially copyable T");
    static_assert(std::is_default_constructible<T>::value, "EventQueue requires default constructible T");
    static_assert(Capacity >= 2, "EventQueue capacity must be at least 2");
    static_assert((Capacity & (Capacity - 1)) == 0, "EventQueue capacity must be a power of two");

public:
    /// @brief Пытается добавить событие в очередь без блокировки.
    /// @param value Событие для добавления.
    /// @return true, если событие добавлено; false при переполнении (счётчик потерь увеличен).
    bool tryPush(const T& value) noexcept
    {
        const size_t head = m_head.load(std::memory_order_relaxed);
        const size_t tail = m_tail.load(std::memory_order_acquire);
        if (head - tail >= Capacity)
        {
            m_dropped.fetch_add(1, std::memory_order_relaxed);
            return false;
        }

        m_buffer[head & kMask] = value;
        m_head.store(head + 1, std::memory_order_release);
        return true;
    }

    /// @brief Пытается извлечь событие из очереди без блокировки.
    /// @param out Получатель события.
    /// @return true, если событие извлечено; false, если очередь пуста.
    bool tryPop(T& out) noexcept
    {
        const size_t tail = m_tail.load(std::memory_order_relaxed);
        const size_t head = m_head.load(std::memory_order_acquire);
        if (tail == head)
        {
            return false;
        }

        out = m_buffer[tail & kMask];
        m_tail.store(tail + 1, std::memory_order_release);
        return true;
    }

    /// @brief Проверяет, пуста ли очередь (приблизительно при конкурентном доступе).
    /// @return true, если очередь пуста.
    bool isEmpty() const noexcept
    {
        return m_tail.load(std::memory_order_acquire) == m_head.load(std::memory_order_acquire);
    }

    /// @brief Проверяет, заполнена ли очередь (для производителя).
    /// @return true, если свободных мест нет.
    bool isFull() const noexcept
    {
        const size_t head = m_head.load(std::memory_order_acquire);
        const size_t tail = m_tail.load(std::memory_order_acquire);
        return head - tail >= Capacity;
    }

    /// @brief Возвращает количество отброшенных при переполнении событий.
    /// @return Счётчик потерь.
    size_t droppedCount() const noexcept
    {
        return m_dropped.load(std::memory_order_relaxed);
    }

    /// @brief Возвращает ёмкость очереди.
    /// @return Ёмкость очереди.
    static constexpr size_t capacity() noexcept
    {
        return Capacity;
    }

private:
    static constexpr size_t kMask = Capacity - 1;

    std::array<T, Capacity> m_buffer{};
    std::atomic<size_t> m_head{0};
    std::atomic<size_t> m_tail{0};
    std::atomic<size_t> m_dropped{0};
};
}
