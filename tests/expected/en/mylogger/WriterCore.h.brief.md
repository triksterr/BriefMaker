File: WriterCore.h

# Class: mylogger::WriterBlock
Завершённый блок лога для записи в файл.
Lines: 17 - 21

## Field: mylogger::WriterBlock::LocalTime timestamp;
Line: 19

## Field: mylogger::WriterBlock::std::string textUtf8;
Line: 20

# Class: mylogger::WriterCore
Чистая логика блоков писателя без WinAPI и реального времени.
Lines: 25 - 87

## Method: mylogger::WriterCore::explicit WriterCore(std::uint64_t idleTimeoutMs = 5000);
Конструктор с настраиваемым таймаутом простоя.
idleTimeoutMs: Таймаут завершения текстового блока, мс (по умолчанию 5000).
Line: 30

## Method: mylogger::WriterCore::void onText(std::wstring_view text, const LocalTime& wallTime, std::uint64_t monotonicMs);
Добавляет печатаемый текст (событие с данными).
text: Текст в UTF-16.
wallTime: Локальное время события (для метки нового блока).
monotonicMs: Монотонное время события, мс.
Line: 36

## Method: mylogger::WriterCore::void onEnter(const LocalTime& wallTime, std::uint64_t monotonicMs);
Добавляет перевод строки (клавиша Enter, событие с данными).
подряд идущие переводы строк схлопываются в один.
Line: 41

## Method: mylogger::WriterCore::void onTab(const LocalTime& wallTime, std::uint64_t monotonicMs);
Добавляет табуляцию (клавиша Tab, событие с данными).
Line: 44

## Method: mylogger::WriterCore::void onSeparator(const LocalTime& wallTime, std::uint64_t monotonicMs);
Добавляет разделитель (навигационная клавиша/клик мыши).
и переводов строк схлопывается в один; сбрасывает таймер 5 секунд.
Line: 49

## Method: mylogger::WriterCore::void onBackspace(std::uint64_t monotonicMs);
Удаляет последний символ активного блока (исправление свитчера раскладки).
monotonicMs: Монотонное время события, мс.
Line: 54

## Method: mylogger::WriterCore::void onClipboard(std::wstring_view text, const LocalTime& wallTime, std::uint64_t monotonicMs);
Добавляет блок буфера обмена (непустой текст).
Line: 58

## Method: mylogger::WriterCore::void onTick(std::uint64_t monotonicMs);
Проверяет таймаут активного блока (вызывается по таймеру).
Line: 61

## Method: mylogger::WriterCore::void flushActiveBlock();
Принудительно закрывает активный текстовый блок (открытие лога/остановка).
Line: 64

## Method: mylogger::WriterCore::std::vector<WriterBlock> takeCompletedBlocks();
Забирает завершённые блоки и очищает внутренний список.
Returns: Завершённые блоки в хронологическом порядке.
Line: 68

## Method: mylogger::WriterCore::bool hasActiveBlock() const noexcept;
Проверяет, открыт ли активный текстовый блок.
Line: 71

## Method: mylogger::WriterCore::std::uint64_t idleTimeoutMs() const noexcept;
Возвращает таймаут простоя активного блока.
Line: 74

## Method: mylogger::WriterCore::void expireIfNeeded(std::uint64_t monotonicMs);
Line: 77

## Method: mylogger::WriterCore::void beginOrContinueBlock(const LocalTime& wallTime, std::uint64_t monotonicMs);
Line: 78

## Method: mylogger::WriterCore::void appendLineBreak(std::uint64_t monotonicMs);
Line: 79

## Field: mylogger::WriterCore::std::uint64_t m_idleTimeoutMs = 5000;
Line: 81

## Field: mylogger::WriterCore::bool m_isBlockOpen = false;
Line: 82

## Field: mylogger::WriterCore::LocalTime m_blockStartTime;
Line: 83

## Field: mylogger::WriterCore::std::uint64_t m_lastDataMs = 0;
Line: 84

## Field: mylogger::WriterCore::BlockBuffer m_buffer;
Line: 85

## Field: mylogger::WriterCore::std::vector<WriterBlock> m_completed;
Line: 86

