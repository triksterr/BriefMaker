Файл: structures.h

# Макрос #define STRUCTURES_MACRO 42
Стр: 8 - 9

# Псевдоним типа: typedef int LegacyInt;
Стр: 10

# Псевдоним типа: using ModernInt = int;
Стр: 12

# Константа: demo::constexpr int kGlobalConstant = 7;
Константа в namespace.
Стр: 17

# Функция: demo::int freeFunction(int x);
Свободная функция в namespace.
x: Вход.
Возвращает: Результат.
Стр: 22

# Функция: demo::nested::void nestedFunction();
Функция вложенного namespace.
Стр: 28

# Функция: demo::int hiddenFunction();
Функция анонимного namespace.
Стр: 35

# Константа: demo::const int kHiddenConstant = 3;
Стр: 37

# Класс: demo::Base
Базовый класс.
Стр: 41 - 54

## Метод: demo::Base::Base();
Конструктор базового класса.
Стр: 45

## Метод: demo::Base::virtual ~Base();
Виртуальный деструктор.
Стр: 47

## Метод: demo::Base::virtual int value() const;
Метод базового класса.
Стр: 50

## Поле: demo::Base::int m_value = 0;
Значение базового класса.
Стр: 53

# Класс: demo::Box
Шаблонный класс-контейнер.
Стр: 59 - 72

## Метод: demo::Box::void add(const T& item);
Добавляет элемент.
item: Элемент.
Стр: 64

## Метод: demo::Box::std::size_t size() const;
Возвращает количество элементов.
Возвращает: Количество.
Стр: 68

## Поле: demo::Box::std::size_t m_size = 0;
Количество элементов.
Стр: 71

# Функция: demo::T identity(T value);
Шаблонная функция.
value: Значение.
Возвращает: То же значение.
Стр: 78

# Перечисление: demo::Color
Перечисление в стиле enum class.
Стр: 81 - 86

## Элемент: demo::Color::Red
Красный цвет.
Стр: 83

## Элемент: demo::Color::Green
Зелёный цвет.
Стр: 84

## Элемент: demo::Color::Blue
Синий цвет.
Стр: 85

# Перечисление: demo::LegacyMode
Классическое перечисление.
Стр: 89 - 93

## Элемент: demo::LegacyMode::Fast
Быстрый режим.
Стр: 91

## Элемент: demo::LegacyMode::Slow
Медленный режим.
Стр: 92

# Класс: demo::Point
Структура с полями.
Стр: 96 - 100

## Поле: demo::Point::int x = 0;
Координата X.
Стр: 98

## Поле: demo::Point::int y = 0;
Координата Y.
Стр: 99

