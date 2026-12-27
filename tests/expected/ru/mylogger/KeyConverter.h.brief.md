Файл: KeyConverter.h

# Константа: mylogger::KeyModifier::inline constexpr std::uint32_t kShift = 1u << 0;
Зажат Shift.
Стр: 16

# Константа: mylogger::KeyModifier::inline constexpr std::uint32_t kCtrl = 1u << 1;
Зажат Ctrl.
Стр: 18

# Константа: mylogger::KeyModifier::inline constexpr std::uint32_t kAlt = 1u << 2;
Зажат Alt.
Стр: 20

# Константа: mylogger::KeyModifier::inline constexpr std::uint32_t kWin = 1u << 3;
Зажат Win.
Стр: 22

# Константа: mylogger::KeyModifier::inline constexpr std::uint32_t kMask = kShift | kCtrl | kAlt | kWin;
Маска всех модификаторов.
Стр: 24

# Константа: mylogger::KeyToggle::inline constexpr std::uint32_t kCapsLock = 1u << 0;
Включён CapsLock.
Стр: 31

# Константа: mylogger::KeyToggle::inline constexpr std::uint32_t kNumLock = 1u << 1;
Включён NumLock.
Стр: 33

# Константа: mylogger::KeyToggle::inline constexpr std::uint32_t kScrollLock = 1u << 2;
Включён ScrollLock.
Стр: 35

# Перечисление: mylogger::KeyClass
Класс сырого события клавиатуры/мыши после чистой классификации.
Стр: 39 - 47

## Элемент: mylogger::KeyClass::Ignore
Событие игнорируется (служебная клавиша, модификатор, комбинация).
Стр: 41

## Элемент: mylogger::KeyClass::Enter
Клавиша Enter (перевод строки).
Стр: 42

## Элемент: mylogger::KeyClass::Tab
Клавиша Tab (табуляция).
Стр: 43

## Элемент: mylogger::KeyClass::Separator
Разделитель: клавиши навигации или клик мыши (перевод строки).
Стр: 44

## Элемент: mylogger::KeyClass::Backspace
Инъектированный Backspace свитчера раскладки (удаление символа).
Стр: 45

## Элемент: mylogger::KeyClass::Printable
Кандидат на печатаемый символ (уточняется через ToUnicodeEx).
Стр: 46

# Функция: mylogger::KeyClass classifyKey(const WriterEvent& event);
Классифицирует сырое событие без обращения к WinAPI.
event: Сырое событие клавиатуры/мыши.
Возвращает: Класс события (Ignore/Enter/Tab/Separator/Printable).
Стр: 52

# Класс: mylogger::KeyConverter
Конвертер сырых событий в текст/действия WriterCore.
Стр: 56 - 63

## Метод: mylogger::KeyConverter::KeyTranslation translate(const WriterEvent& event) const;
Преобразует сырое событие клавиатуры/мыши в действие/текст.
event: Сырое событие.
Возвращает: Действие и (для KeyAction::Text) распознанный печатаемый текст.
Стр: 62

