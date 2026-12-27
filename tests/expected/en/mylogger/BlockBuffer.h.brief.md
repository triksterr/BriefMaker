File: BlockBuffer.h

# Class: mylogger::BlockBuffer
Буфер текста текущего блока ввода.
Физические Backspace/Del игнорируются; removeLastChar применяется для
исправлений автоматического переключения раскладки (Caramba Switcher и т.п.).
Lines: 14 - 48

## Method: mylogger::BlockBuffer::void append(wchar_t ch);
Добавляет один Unicode-символ (UTF-16 code unit) в конец блока.
ch: Символ для добавления.
Line: 19

## Method: mylogger::BlockBuffer::void append(const std::wstring& text);
Добавляет строку символов в конец блока.
text: Строка UTF-16 для добавления.
Line: 23

## Method: mylogger::BlockBuffer::void appendNewLine();
Добавляет перевод строки (клавиша Enter).
Line: 26

## Method: mylogger::BlockBuffer::void appendTab();
Добавляет символ табуляции (клавиша Tab).
Line: 29

## Method: mylogger::BlockBuffer::bool removeLastChar();
Удаляет последний Unicode-символ (с учётом суррогатной пары) из конца буфера.
Returns: true, если символ удалён; false, если буфер пуст.
Line: 33

## Method: mylogger::BlockBuffer::void clear();
Очищает буфер.
Line: 36

## Method: mylogger::BlockBuffer::bool isEmpty() const;
Проверяет, пуст ли буфер.
Returns: true, если буфер не содержит символов.
Line: 40

## Method: mylogger::BlockBuffer::const std::wstring& getText() const;
Возвращает накопленный текст блока.
Returns: Текст блока в UTF-16.
Line: 44

## Field: mylogger::BlockBuffer::std::wstring m_text;
Line: 47

