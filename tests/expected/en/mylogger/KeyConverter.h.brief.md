File: KeyConverter.h

# Constant: mylogger::KeyModifier::inline constexpr std::uint32_t kShift = 1u << 0;
Зажат Shift.
Line: 16

# Constant: mylogger::KeyModifier::inline constexpr std::uint32_t kCtrl = 1u << 1;
Зажат Ctrl.
Line: 18

# Constant: mylogger::KeyModifier::inline constexpr std::uint32_t kAlt = 1u << 2;
Зажат Alt.
Line: 20

# Constant: mylogger::KeyModifier::inline constexpr std::uint32_t kWin = 1u << 3;
Зажат Win.
Line: 22

# Constant: mylogger::KeyModifier::inline constexpr std::uint32_t kMask = kShift | kCtrl | kAlt | kWin;
Маска всех модификаторов.
Line: 24

# Constant: mylogger::KeyToggle::inline constexpr std::uint32_t kCapsLock = 1u << 0;
Включён CapsLock.
Line: 31

# Constant: mylogger::KeyToggle::inline constexpr std::uint32_t kNumLock = 1u << 1;
Включён NumLock.
Line: 33

# Constant: mylogger::KeyToggle::inline constexpr std::uint32_t kScrollLock = 1u << 2;
Включён ScrollLock.
Line: 35

# Enum: mylogger::KeyClass
Класс сырого события клавиатуры/мыши после чистой классификации.
Lines: 39 - 47

## Enumerator: mylogger::KeyClass::Ignore
Событие игнорируется (служебная клавиша, модификатор, комбинация).
Line: 41

## Enumerator: mylogger::KeyClass::Enter
Клавиша Enter (перевод строки).
Line: 42

## Enumerator: mylogger::KeyClass::Tab
Клавиша Tab (табуляция).
Line: 43

## Enumerator: mylogger::KeyClass::Separator
Разделитель: клавиши навигации или клик мыши (перевод строки).
Line: 44

## Enumerator: mylogger::KeyClass::Backspace
Инъектированный Backspace свитчера раскладки (удаление символа).
Line: 45

## Enumerator: mylogger::KeyClass::Printable
Кандидат на печатаемый символ (уточняется через ToUnicodeEx).
Line: 46

# Function: mylogger::KeyClass classifyKey(const WriterEvent& event);
Классифицирует сырое событие без обращения к WinAPI.
event: Сырое событие клавиатуры/мыши.
Returns: Класс события (Ignore/Enter/Tab/Separator/Printable).
Line: 52

# Class: mylogger::KeyConverter
Конвертер сырых событий в текст/действия WriterCore.
Lines: 56 - 63

## Method: mylogger::KeyConverter::KeyTranslation translate(const WriterEvent& event) const;
Преобразует сырое событие клавиатуры/мыши в действие/текст.
event: Сырое событие.
Returns: Действие и (для KeyAction::Text) распознанный печатаемый текст.
Line: 62

