File: comments.h

# Class: CommentedClass
Класс с Doxygen-описанием в стиле тройного слэша.
Вторая строка описания класса.
Lines: 8 - 60

## Field: CommentedClass::int leadingField = 0;
Поле с ведущим Doxygen-комментарием.
Line: 12

## Field: CommentedClass::int trailingSlashField = 1;
Поле с инлайн-комментарием тройной слэш.
Line: 14

## Field: CommentedClass::int trailingBangField = 2;
Поле с инлайн-комментарием //!<.
Line: 15

## Field: CommentedClass::int trailingBlockField = 3;
Инлайн-блочный комментарий.
Line: 16

## Field: CommentedClass::int trailingQtField = 4;
Qt-инлайн комментарий.
Line: 17

## Method: CommentedClass::CommentedClass();
Обычный однострочный комментарий над конструктором.
Инлайн после объявления конструктора.
Line: 20

## Field: CommentedClass::int afterLeadingDoxygen = 5;
Инлайн-Doxygen с третьим слэшем и угловой скобкой.
Line: 23

## Method: CommentedClass::void multilineSlashComment();
Первая строка обычного многострочного комментария.
Вторая строка обычного многострочного комментария.
Третья строка обычного многострочного комментария.
Line: 28

## Method: CommentedClass::void multilineBlockComment();
Обычный многострочный блочный комментарий.
Вторая строка блочного комментария.
Line: 32

## Method: CommentedClass::int doxygenMethod(int arg);
Полный Doxygen-блок с пустой строкой.
arg: Параметр метода.
Returns: Результат метода.
Line: 40

## Method: CommentedClass::void oneLineMethod()
Однострочный метод с телом и хвостовым комментарием.
Хвостовой комментарий после метода.
Line: 43

## Method: CommentedClass::void afterDecorativeSeparator();
Декоративный разделитель должен отбрасываться.
Line: 48

## Field: CommentedClass::int separatedField = 6;
Line: 53

## Field: CommentedClass::int previousWithInline = 7;
Комментарий предыдущего поля.
Line: 55

## Field: CommentedClass::int nextWithoutComment = 8;
Line: 56

## Field: CommentedClass::int previousWithOwnInline = 9;
Свой комментарий поля.
Line: 58

## Field: CommentedClass::int nextWithOwnInline = 10;
Свой комментарий следующего поля.
Line: 59

# Class: AfterBlankLine
Lines: 64 - 66

# Function: int doubleValue(int value);
Функция с многострочным Doxygen-комментарием.
value: Входное значение.
Returns: Удвоенное значение.
Line: 71

