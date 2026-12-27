Файл: EventQueue.h

# Класс: mylogger::SpscQueue
Неблокирующая очередь «один производитель — один потребитель».
блокировок и динамических аллокаций в tryPush/tryPop нет.
Стр: 19 - 99

## Метод: mylogger::SpscQueue::bool tryPush(const T& value) noexcept
Пытается добавить событие в очередь без блокировки.
value: Событие для добавления.
Возвращает: true, если событие добавлено; false при переполнении (счётчик потерь увеличен).
Стр: 30 - 43

## Метод: mylogger::SpscQueue::bool tryPop(T& out) noexcept
Пытается извлечь событие из очереди без блокировки.
out: Получатель события.
Возвращает: true, если событие извлечено; false, если очередь пуста.
Стр: 48 - 60

## Метод: mylogger::SpscQueue::bool isEmpty() const noexcept
Проверяет, пуста ли очередь (приблизительно при конкурентном доступе).
Возвращает: true, если очередь пуста.
Стр: 64 - 67

## Метод: mylogger::SpscQueue::bool isFull() const noexcept
Проверяет, заполнена ли очередь (для производителя).
Возвращает: true, если свободных мест нет.
Стр: 71 - 76

## Метод: mylogger::SpscQueue::size_t droppedCount() const noexcept
Возвращает количество отброшенных при переполнении событий.
Возвращает: Счётчик потерь.
Стр: 80 - 83

## Метод: mylogger::SpscQueue::static constexpr size_t capacity() noexcept
Возвращает ёмкость очереди.
Возвращает: Ёмкость очереди.
Стр: 87 - 90

## Поле: mylogger::SpscQueue::static constexpr size_t kMask = Capacity - 1;
Стр: 93

## Поле: mylogger::SpscQueue::std::array<T, Capacity> m_buffer{};
Стр: 95

## Поле: mylogger::SpscQueue::std::atomic<size_t> m_head{0};
Стр: 96

## Поле: mylogger::SpscQueue::std::atomic<size_t> m_tail{0};
Стр: 97

## Поле: mylogger::SpscQueue::std::atomic<size_t> m_dropped{0};
Стр: 98

