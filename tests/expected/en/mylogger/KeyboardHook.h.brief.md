File: KeyboardHook.h

# Function: mylogger::std::uint32_t getSystemModifiers() noexcept;
Возвращает актуальную маску зажатых модификаторов из состояния ОС (GetAsyncKeyState).
Returns: Маска KeyModifier.
Line: 16

# Class: mylogger::KeyboardStateTracker
Чистый трекер состояния модификаторов и переключателей клавиатуры.
Lines: 19 - 59

## Method: mylogger::KeyboardStateTracker::explicit KeyboardStateTracker(bool capsLock = false, bool numLock = false, bool scrollLock = false) noexcept;
Конструктор с начальными состояниями переключателей.
capsLock: Начальное состояние CapsLock.
numLock: Начальное состояние NumLock.
scrollLock: Начальное состояние ScrollLock.
Line: 26

## Method: mylogger::KeyboardStateTracker::void update(std::uint32_t vkCode, bool isKeyDown) noexcept;
Обновляет состояние по событию клавиши.
vkCode: Виртуальный код клавиши.
isKeyDown: true — нажатие, false — отпускание.
Line: 31

## Method: mylogger::KeyboardStateTracker::std::uint32_t modifiers() const noexcept;
Возвращает битовую маску зажатых модификаторов (KeyModifier).
Returns: Маска модификаторов.
Line: 35

## Method: mylogger::KeyboardStateTracker::std::uint32_t toggles() const noexcept;
Возвращает битовую маску переключателей (KeyToggle).
Returns: Маска переключателей.
Line: 39

## Field: mylogger::KeyboardStateTracker::bool m_leftShift = false;
Зажат левый Shift.
Line: 42

## Field: mylogger::KeyboardStateTracker::bool m_rightShift = false;
Зажат правый Shift.
Line: 43

## Field: mylogger::KeyboardStateTracker::bool m_genericShift = false;
Зажат обобщённый Shift.
Line: 44

## Field: mylogger::KeyboardStateTracker::bool m_leftCtrl = false;
Зажат левый Ctrl.
Line: 45

## Field: mylogger::KeyboardStateTracker::bool m_rightCtrl = false;
Зажат правый Ctrl.
Line: 46

## Field: mylogger::KeyboardStateTracker::bool m_genericCtrl = false;
Зажат обобщённый Ctrl.
Line: 47

## Field: mylogger::KeyboardStateTracker::bool m_leftAlt = false;
Зажат левый Alt.
Line: 48

## Field: mylogger::KeyboardStateTracker::bool m_rightAlt = false;
Зажат правый Alt.
Line: 49

## Field: mylogger::KeyboardStateTracker::bool m_genericAlt = false;
Зажат обобщённый Alt.
Line: 50

## Field: mylogger::KeyboardStateTracker::bool m_leftWin = false;
Зажат левый Win.
Line: 51

## Field: mylogger::KeyboardStateTracker::bool m_rightWin = false;
Зажат правый Win.
Line: 52

## Field: mylogger::KeyboardStateTracker::bool m_capsLock = false;
Включён CapsLock.
Line: 53

## Field: mylogger::KeyboardStateTracker::bool m_numLock = false;
Включён NumLock.
Line: 54

## Field: mylogger::KeyboardStateTracker::bool m_scrollLock = false;
Включён ScrollLock.
Line: 55

## Field: mylogger::KeyboardStateTracker::bool m_capsDown = false;
Клавиша CapsLock удерживается.
Line: 56

## Field: mylogger::KeyboardStateTracker::bool m_numDown = false;
Клавиша NumLock удерживается.
Line: 57

## Field: mylogger::KeyboardStateTracker::bool m_scrollDown = false;
Клавиша ScrollLock удерживается.
Line: 58

# Class: mylogger::KeyboardHook
Глобальный низкоуровневый хук клавиатуры (WH_KEYBOARD_LL).
Lines: 62 - 105

## Method: mylogger::KeyboardHook::KeyboardHook() = default;
Line: 65

## Method: mylogger::KeyboardHook::~KeyboardHook();
Line: 66

## Method: mylogger::KeyboardHook::KeyboardHook(const KeyboardHook&) = delete;
Line: 68

## Method: mylogger::KeyboardHook::KeyboardHook& operator=(const KeyboardHook&) = delete;
Line: 69

## Method: mylogger::KeyboardHook::bool start(LogWriter& writer, const PasswordGuard* passwordGuard = nullptr);
Устанавливает хук клавиатуры.
writer: Поток-писатель, получающий POD-события.
passwordGuard: Защита секретов (может быть nullptr — без проверки парольных полей).
Returns: true при успешной установке хука.
Line: 75

## Method: mylogger::KeyboardHook::void stop();
Снимает хук (идемпотентно).
Line: 78

## Method: mylogger::KeyboardHook::bool isInstalled() const noexcept;
Проверяет, установлен ли хук.
Returns: true, если хук установлен.
Line: 82

## Method: mylogger::KeyboardHook::const KeyboardStateTracker& state() const noexcept;
Возвращает текущее состояние клавиатуры (для хука мыши/тестов).
Returns: Константная ссылка на трекер состояния.
Line: 86

## Method: mylogger::KeyboardHook::static LRESULT CALLBACK hookProc(int nCode, WPARAM wParam, LPARAM lParam);
Статический колбэк низкоуровневого хука клавиатуры.
nCode: Код хука.
wParam: Тип события (WM_KEYDOWN/WM_KEYUP и т.п.).
lParam: Указатель на KBDLLHOOKSTRUCT.
Returns: Результат CallNextHookEx.
Line: 94

## Method: mylogger::KeyboardHook::void handleKeyEvent(WPARAM wParam, const KBDLLHOOKSTRUCT& data) noexcept;
Обрабатывает событие клавиатуры без аллокаций и блокировок.
wParam: Тип события.
data: Данные KBDLLHOOKSTRUCT.
Line: 99

## Field: mylogger::KeyboardHook::LogWriter* m_writer = nullptr;
Поток-писатель (не владеет).
Line: 101

## Field: mylogger::KeyboardHook::const PasswordGuard* m_passwordGuard = nullptr;
Защита секретов (не владеет).
Line: 102

## Field: mylogger::KeyboardHook::HHOOK m_hook = nullptr;
Хэндл установленного хука.
Line: 103

## Field: mylogger::KeyboardHook::KeyboardStateTracker m_state;
Состояние модификаторов/тоглов.
Line: 104

