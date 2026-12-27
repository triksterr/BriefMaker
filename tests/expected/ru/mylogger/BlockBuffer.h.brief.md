Файл: BlockBuffer.h

# Класс: mylogger::BlockBuffer
Буфер текста текущего блока ввода.
Физические Backspace/Del игнорируются; removeLastChar применяется для
исправлений автоматического переключения раскладки (Caramba Switcher и т.п.).
Стр: 14 - 48

## Метод: mylogger::BlockBuffer::void append(wchar_t ch);
Добавляет один Unicode-символ (UTF-16 code unit) в конец блока.
ch: Символ для добавления.
Стр: 19

## Метод: mylogger::BlockBuffer::void append(const std::wstring& text);
Добавляет строку символов в конец блока.
text: Строка UTF-16 для добавления.
Стр: 23

## Метод: mylogger::BlockBuffer::void appendNewLine();
Добавляет перевод строки (клавиша Enter).
Стр: 26

## Метод: mylogger::BlockBuffer::void appendTab();
Добавляет символ табуляции (клавиша Tab).
Стр: 29

## Метод: mylogger::BlockBuffer::bool removeLastChar();
Удаляет последний Unicode-символ (с учётом суррогатной пары) из конца буфера.
Возвращает: true, если символ удалён; false, если буфер пуст.
Стр: 33

## Метод: mylogger::BlockBuffer::void clear();
Очищает буфер.
Стр: 36

## Метод: mylogger::BlockBuffer::bool isEmpty() const;
Проверяет, пуст ли буфер.
Возвращает: true, если буфер не содержит символов.
Стр: 40

## Метод: mylogger::BlockBuffer::const std::wstring& getText() const;
Возвращает накопленный текст блока.
Возвращает: Текст блока в UTF-16.
Стр: 44

## Поле: mylogger::BlockBuffer::std::wstring m_text;
Стр: 47

