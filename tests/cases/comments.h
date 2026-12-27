// @file comments.h
// Тестовый заголовок со всеми вариантами комментариев.

#pragma once

/// @brief Класс с Doxygen-описанием в стиле тройного слэша.
/// Вторая строка описания класса.
class CommentedClass
{
public:
    /// @brief Поле с ведущим Doxygen-комментарием.
    int leadingField = 0;

    int trailingSlashField = 1; ///< Поле с инлайн-комментарием тройной слэш.
    int trailingBangField = 2; //!< Поле с инлайн-комментарием //!<.
    int trailingBlockField = 3; /**< Инлайн-блочный комментарий. */
    int trailingQtField = 4; /*!< Qt-инлайн комментарий. */

    // Обычный однострочный комментарий над конструктором.
    CommentedClass(); // Инлайн после объявления конструктора.

    ///< @brief Инлайн-Doxygen с третьим слэшем и угловой скобкой.
    int afterLeadingDoxygen = 5;

    // Первая строка обычного многострочного комментария.
    // Вторая строка обычного многострочного комментария.
    // Третья строка обычного многострочного комментария.
    void multilineSlashComment();

    /* Обычный многострочный блочный комментарий.
       Вторая строка блочного комментария. */
    void multilineBlockComment();

    /**
     * @brief Полный Doxygen-блок с пустой строкой.
     *
     * @param arg Параметр метода.
     * @return Результат метода.
     */
    int doxygenMethod(int arg);

    /// @brief Однострочный метод с телом и хвостовым комментарием.
    void oneLineMethod() { } // Хвостовой комментарий после метода.

    // ==========================================
    // Декоративный разделитель должен отбрасываться.
    // ------------------------------------------
    void afterDecorativeSeparator();

private:
    // Этот комментарий отделён пустой строкой и не должен привязываться.

    int separatedField = 6;

    int previousWithInline = 7; ///< Комментарий предыдущего поля.
    int nextWithoutComment = 8;

    int previousWithOwnInline = 9; ///< Свой комментарий поля.
    int nextWithOwnInline = 10; ///< Свой комментарий следующего поля.
};

/// @brief Класс после пустой строки от предыдущего комментария.

class AfterBlankLine
{
};

/// @brief Функция с многострочным Doxygen-комментарием.
/// @param value Входное значение.
/// @return Удвоенное значение.
int doubleValue(int value);
