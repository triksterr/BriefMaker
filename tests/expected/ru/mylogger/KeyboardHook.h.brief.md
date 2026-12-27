Файл: KeyboardHook.h

# Функция: mylogger::std::uint32_t getSystemModifiers() noexcept;
Возвращает актуальную маску зажатых модификаторов из состояния ОС (GetAsyncKeyState).
Возвращает: Маска KeyModifier.
Стр: 16

# Класс: mylogger::KeyboardStateTracker
Чистый трекер состояния модификаторов и переключателей клавиатуры.
Стр: 19 - 59

## Метод: mylogger::KeyboardStateTracker::explicit KeyboardStateTracker(bool capsLock = false, bool numLock = false, bool scrollLock = false) noexcept;
Конструктор с начальными состояниями переключателей.
capsLock: Начальное состояние CapsLock.
numLock: Начальное состояние NumLock.
scrollLock: Начальное состояние ScrollLock.
Стр: 26

## Метод: mylogger::KeyboardStateTracker::void update(std::uint32_t vkCode, bool isKeyDown) noexcept;
Обновляет состояние по событию клавиши.
vkCode: Виртуальный код клавиши.
isKeyDown: true — нажатие, false — отпускание.
Стр: 31

## Метод: mylogger::KeyboardStateTracker::std::uint32_t modifiers() const noexcept;
Возвращает битовую маску зажатых модификаторов (KeyModifier).
Возвращает: Маска модификаторов.
Стр: 35

## Метод: mylogger::KeyboardStateTracker::std::uint32_t toggles() const noexcept;
Возвращает битовую маску переключателей (KeyToggle).
Возвращает: Маска переключателей.
Стр: 39

## Поле: mylogger::KeyboardStateTracker::bool m_leftShift = false;
Зажат левый Shift.
Стр: 42

## Поле: mylogger::KeyboardStateTracker::bool m_rightShift = false;
Зажат правый Shift.
Стр: 43

## Поле: mylogger::KeyboardStateTracker::bool m_genericShift = false;
Зажат обобщённый Shift.
Стр: 44

## Поле: mylogger::KeyboardStateTracker::bool m_leftCtrl = false;
Зажат левый Ctrl.
Стр: 45

## Поле: mylogger::KeyboardStateTracker::bool m_rightCtrl = false;
Зажат правый Ctrl.
Стр: 46

## Поле: mylogger::KeyboardStateTracker::bool m_genericCtrl = false;
Зажат обобщённый Ctrl.
Стр: 47

## Поле: mylogger::KeyboardStateTracker::bool m_leftAlt = false;
Зажат левый Alt.
Стр: 48

## Поле: mylogger::KeyboardStateTracker::bool m_rightAlt = false;
Зажат правый Alt.
Стр: 49

## Поле: mylogger::KeyboardStateTracker::bool m_genericAlt = false;
Зажат обобщённый Alt.
Стр: 50

## Поле: mylogger::KeyboardStateTracker::bool m_leftWin = false;
Зажат левый Win.
Стр: 51

## Поле: mylogger::KeyboardStateTracker::bool m_rightWin = false;
Зажат правый Win.
Стр: 52

## Поле: mylogger::KeyboardStateTracker::bool m_capsLock = false;
Включён CapsLock.
Стр: 53

## Поле: mylogger::KeyboardStateTracker::bool m_numLock = false;
Включён NumLock.
Стр: 54

## Поле: mylogger::KeyboardStateTracker::bool m_scrollLock = false;
Включён ScrollLock.
Стр: 55

## Поле: mylogger::KeyboardStateTracker::bool m_capsDown = false;
Клавиша CapsLock удерживается.
Стр: 56

## Поле: mylogger::KeyboardStateTracker::bool m_numDown = false;
Клавиша NumLock удерживается.
Стр: 57

## Поле: mylogger::KeyboardStateTracker::bool m_scrollDown = false;
Клавиша ScrollLock удерживается.
Стр: 58

# Класс: mylogger::KeyboardHook
Глобальный низкоуровневый хук клавиатуры (WH_KEYBOARD_LL).
Стр: 62 - 105

## Метод: mylogger::KeyboardHook::KeyboardHook() = default;
Стр: 65

## Метод: mylogger::KeyboardHook::~KeyboardHook();
Стр: 66

## Метод: mylogger::KeyboardHook::KeyboardHook(const KeyboardHook&) = delete;
Стр: 68

## Метод: mylogger::KeyboardHook::KeyboardHook& operator=(const KeyboardHook&) = delete;
Стр: 69

## Метод: mylogger::KeyboardHook::bool start(LogWriter& writer, const PasswordGuard* passwordGuard = nullptr);
Устанавливает хук клавиатуры.
writer: Поток-писатель, получающий POD-события.
passwordGuard: Защита секретов (может быть nullptr — без проверки парольных полей).
Возвращает: true при успешной установке хука.
Стр: 75

## Метод: mylogger::KeyboardHook::void stop();
Снимает хук (идемпотентно).
Стр: 78

## Метод: mylogger::KeyboardHook::bool isInstalled() const noexcept;
Проверяет, установлен ли хук.
Возвращает: true, если хук установлен.
Стр: 82

## Метод: mylogger::KeyboardHook::const KeyboardStateTracker& state() const noexcept;
Возвращает текущее состояние клавиатуры (для хука мыши/тестов).
Возвращает: Константная ссылка на трекер состояния.
Стр: 86

## Метод: mylogger::KeyboardHook::static LRESULT CALLBACK hookProc(int nCode, WPARAM wParam, LPARAM lParam);
Статический колбэк низкоуровневого хука клавиатуры.
nCode: Код хука.
wParam: Тип события (WM_KEYDOWN/WM_KEYUP и т.п.).
lParam: Указатель на KBDLLHOOKSTRUCT.
Возвращает: Результат CallNextHookEx.
Стр: 94

## Метод: mylogger::KeyboardHook::void handleKeyEvent(WPARAM wParam, const KBDLLHOOKSTRUCT& data) noexcept;
Обрабатывает событие клавиатуры без аллокаций и блокировок.
wParam: Тип события.
data: Данные KBDLLHOOKSTRUCT.
Стр: 99

## Поле: mylogger::KeyboardHook::LogWriter* m_writer = nullptr;
Поток-писатель (не владеет).
Стр: 101

## Поле: mylogger::KeyboardHook::const PasswordGuard* m_passwordGuard = nullptr;
Защита секретов (не владеет).
Стр: 102

## Поле: mylogger::KeyboardHook::HHOOK m_hook = nullptr;
Хэндл установленного хука.
Стр: 103

## Поле: mylogger::KeyboardHook::KeyboardStateTracker m_state;
Состояние модификаторов/тоглов.
Стр: 104

