File: EventQueue.h

# Class: mylogger::SpscQueue
Неблокирующая очередь «один производитель — один потребитель».
блокировок и динамических аллокаций в tryPush/tryPop нет.
Lines: 19 - 99

## Method: mylogger::SpscQueue::bool tryPush(const T& value) noexcept
Пытается добавить событие в очередь без блокировки.
value: Событие для добавления.
Returns: true, если событие добавлено; false при переполнении (счётчик потерь увеличен).
Lines: 30 - 43

## Method: mylogger::SpscQueue::bool tryPop(T& out) noexcept
Пытается извлечь событие из очереди без блокировки.
out: Получатель события.
Returns: true, если событие извлечено; false, если очередь пуста.
Lines: 48 - 60

## Method: mylogger::SpscQueue::bool isEmpty() const noexcept
Проверяет, пуста ли очередь (приблизительно при конкурентном доступе).
Returns: true, если очередь пуста.
Lines: 64 - 67

## Method: mylogger::SpscQueue::bool isFull() const noexcept
Проверяет, заполнена ли очередь (для производителя).
Returns: true, если свободных мест нет.
Lines: 71 - 76

## Method: mylogger::SpscQueue::size_t droppedCount() const noexcept
Возвращает количество отброшенных при переполнении событий.
Returns: Счётчик потерь.
Lines: 80 - 83

## Method: mylogger::SpscQueue::static constexpr size_t capacity() noexcept
Возвращает ёмкость очереди.
Returns: Ёмкость очереди.
Lines: 87 - 90

## Field: mylogger::SpscQueue::static constexpr size_t kMask = Capacity - 1;
Line: 93

## Field: mylogger::SpscQueue::std::array<T, Capacity> m_buffer{};
Line: 95

## Field: mylogger::SpscQueue::std::atomic<size_t> m_head{0};
Line: 96

## Field: mylogger::SpscQueue::std::atomic<size_t> m_tail{0};
Line: 97

## Field: mylogger::SpscQueue::std::atomic<size_t> m_dropped{0};
Line: 98

