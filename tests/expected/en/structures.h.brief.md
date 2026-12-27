File: structures.h

# Macro #define STRUCTURES_MACRO 42
Lines: 8 - 9

# TypeAlias: typedef int LegacyInt;
Line: 10

# TypeAlias: using ModernInt = int;
Line: 12

# Constant: demo::constexpr int kGlobalConstant = 7;
Константа в namespace.
Line: 17

# Function: demo::int freeFunction(int x);
Свободная функция в namespace.
x: Вход.
Returns: Результат.
Line: 22

# Function: demo::nested::void nestedFunction();
Функция вложенного namespace.
Line: 28

# Function: demo::int hiddenFunction();
Функция анонимного namespace.
Line: 35

# Constant: demo::const int kHiddenConstant = 3;
Line: 37

# Class: demo::Base
Базовый класс.
Lines: 41 - 54

## Method: demo::Base::Base();
Конструктор базового класса.
Line: 45

## Method: demo::Base::virtual ~Base();
Виртуальный деструктор.
Line: 47

## Method: demo::Base::virtual int value() const;
Метод базового класса.
Line: 50

## Field: demo::Base::int m_value = 0;
Значение базового класса.
Line: 53

# Class: demo::Box
Шаблонный класс-контейнер.
Lines: 59 - 72

## Method: demo::Box::void add(const T& item);
Добавляет элемент.
item: Элемент.
Line: 64

## Method: demo::Box::std::size_t size() const;
Возвращает количество элементов.
Returns: Количество.
Line: 68

## Field: demo::Box::std::size_t m_size = 0;
Количество элементов.
Line: 71

# Function: demo::T identity(T value);
Шаблонная функция.
value: Значение.
Returns: То же значение.
Line: 78

# Enum: demo::Color
Перечисление в стиле enum class.
Lines: 81 - 86

## Enumerator: demo::Color::Red
Красный цвет.
Line: 83

## Enumerator: demo::Color::Green
Зелёный цвет.
Line: 84

## Enumerator: demo::Color::Blue
Синий цвет.
Line: 85

# Enum: demo::LegacyMode
Классическое перечисление.
Lines: 89 - 93

## Enumerator: demo::LegacyMode::Fast
Быстрый режим.
Line: 91

## Enumerator: demo::LegacyMode::Slow
Медленный режим.
Line: 92

# Class: demo::Point
Структура с полями.
Lines: 96 - 100

## Field: demo::Point::int x = 0;
Координата X.
Line: 98

## Field: demo::Point::int y = 0;
Координата Y.
Line: 99

