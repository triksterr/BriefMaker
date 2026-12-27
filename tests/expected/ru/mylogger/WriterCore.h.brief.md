Файл: WriterCore.h

# Класс: mylogger::WriterBlock
Завершённый блок лога для записи в файл.
Стр: 17 - 21

## Поле: mylogger::WriterBlock::LocalTime timestamp;
Стр: 19

## Поле: mylogger::WriterBlock::std::string textUtf8;
Стр: 20

# Класс: mylogger::WriterCore
Чистая логика блоков писателя без WinAPI и реального времени.
Стр: 25 - 87

## Метод: mylogger::WriterCore::explicit WriterCore(std::uint64_t idleTimeoutMs = 5000);
Конструктор с настраиваемым таймаутом простоя.
idleTimeoutMs: Таймаут завершения текстового блока, мс (по умолчанию 5000).
Стр: 30

## Метод: mylogger::WriterCore::void onText(std::wstring_view text, const LocalTime& wallTime, std::uint64_t monotonicMs);
Добавляет печатаемый текст (событие с данными).
text: Текст в UTF-16.
wallTime: Локальное время события (для метки нового блока).
monotonicMs: Монотонное время события, мс.
Стр: 36

## Метод: mylogger::WriterCore::void onEnter(const LocalTime& wallTime, std::uint64_t monotonicMs);
Добавляет перевод строки (клавиша Enter, событие с данными).
подряд идущие переводы строк схлопываются в один.
Стр: 41

## Метод: mylogger::WriterCore::void onTab(const LocalTime& wallTime, std::uint64_t monotonicMs);
Добавляет табуляцию (клавиша Tab, событие с данными).
Стр: 44

## Метод: mylogger::WriterCore::void onSeparator(const LocalTime& wallTime, std::uint64_t monotonicMs);
Добавляет разделитель (навигационная клавиша/клик мыши).
и переводов строк схлопывается в один; сбрасывает таймер 5 секунд.
Стр: 49

## Метод: mylogger::WriterCore::void onBackspace(std::uint64_t monotonicMs);
Удаляет последний символ активного блока (исправление свитчера раскладки).
monotonicMs: Монотонное время события, мс.
Стр: 54

## Метод: mylogger::WriterCore::void onClipboard(std::wstring_view text, const LocalTime& wallTime, std::uint64_t monotonicMs);
Добавляет блок буфера обмена (непустой текст).
Стр: 58

## Метод: mylogger::WriterCore::void onTick(std::uint64_t monotonicMs);
Проверяет таймаут активного блока (вызывается по таймеру).
Стр: 61

## Метод: mylogger::WriterCore::void flushActiveBlock();
Принудительно закрывает активный текстовый блок (открытие лога/остановка).
Стр: 64

## Метод: mylogger::WriterCore::std::vector<WriterBlock> takeCompletedBlocks();
Забирает завершённые блоки и очищает внутренний список.
Возвращает: Завершённые блоки в хронологическом порядке.
Стр: 68

## Метод: mylogger::WriterCore::bool hasActiveBlock() const noexcept;
Проверяет, открыт ли активный текстовый блок.
Стр: 71

## Метод: mylogger::WriterCore::std::uint64_t idleTimeoutMs() const noexcept;
Возвращает таймаут простоя активного блока.
Стр: 74

## Метод: mylogger::WriterCore::void expireIfNeeded(std::uint64_t monotonicMs);
Стр: 77

## Метод: mylogger::WriterCore::void beginOrContinueBlock(const LocalTime& wallTime, std::uint64_t monotonicMs);
Стр: 78

## Метод: mylogger::WriterCore::void appendLineBreak(std::uint64_t monotonicMs);
Стр: 79

## Поле: mylogger::WriterCore::std::uint64_t m_idleTimeoutMs = 5000;
Стр: 81

## Поле: mylogger::WriterCore::bool m_isBlockOpen = false;
Стр: 82

## Поле: mylogger::WriterCore::LocalTime m_blockStartTime;
Стр: 83

## Поле: mylogger::WriterCore::std::uint64_t m_lastDataMs = 0;
Стр: 84

## Поле: mylogger::WriterCore::BlockBuffer m_buffer;
Стр: 85

## Поле: mylogger::WriterCore::std::vector<WriterBlock> m_completed;
Стр: 86

