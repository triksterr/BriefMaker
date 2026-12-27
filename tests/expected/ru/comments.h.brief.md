Файл: comments.h

# Класс: CommentedClass
Класс с Doxygen-описанием в стиле тройного слэша.
Вторая строка описания класса.
Стр: 8 - 60

## Поле: CommentedClass::int leadingField = 0;
Поле с ведущим Doxygen-комментарием.
Стр: 12

## Поле: CommentedClass::int trailingSlashField = 1;
Поле с инлайн-комментарием тройной слэш.
Стр: 14

## Поле: CommentedClass::int trailingBangField = 2;
Поле с инлайн-комментарием //!<.
Стр: 15

## Поле: CommentedClass::int trailingBlockField = 3;
Инлайн-блочный комментарий.
Стр: 16

## Поле: CommentedClass::int trailingQtField = 4;
Qt-инлайн комментарий.
Стр: 17

## Метод: CommentedClass::CommentedClass();
Обычный однострочный комментарий над конструктором.
Инлайн после объявления конструктора.
Стр: 20

## Поле: CommentedClass::int afterLeadingDoxygen = 5;
Инлайн-Doxygen с третьим слэшем и угловой скобкой.
Стр: 23

## Метод: CommentedClass::void multilineSlashComment();
Первая строка обычного многострочного комментария.
Вторая строка обычного многострочного комментария.
Третья строка обычного многострочного комментария.
Стр: 28

## Метод: CommentedClass::void multilineBlockComment();
Обычный многострочный блочный комментарий.
Вторая строка блочного комментария.
Стр: 32

## Метод: CommentedClass::int doxygenMethod(int arg);
Полный Doxygen-блок с пустой строкой.
arg: Параметр метода.
Возвращает: Результат метода.
Стр: 40

## Метод: CommentedClass::void oneLineMethod()
Однострочный метод с телом и хвостовым комментарием.
Хвостовой комментарий после метода.
Стр: 43

## Метод: CommentedClass::void afterDecorativeSeparator();
Декоративный разделитель должен отбрасываться.
Стр: 48

## Поле: CommentedClass::int separatedField = 6;
Стр: 53

## Поле: CommentedClass::int previousWithInline = 7;
Комментарий предыдущего поля.
Стр: 55

## Поле: CommentedClass::int nextWithoutComment = 8;
Стр: 56

## Поле: CommentedClass::int previousWithOwnInline = 9;
Свой комментарий поля.
Стр: 58

## Поле: CommentedClass::int nextWithOwnInline = 10;
Свой комментарий следующего поля.
Стр: 59

# Класс: AfterBlankLine
Стр: 64 - 66

# Функция: int doubleValue(int value);
Функция с многострочным Doxygen-комментарием.
value: Входное значение.
Возвращает: Удвоенное значение.
Стр: 71

