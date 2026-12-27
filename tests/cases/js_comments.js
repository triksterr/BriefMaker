// @file js_comments.js
// Тестовый JS-файл со всеми вариантами комментариев.

/// @brief Константа с Doxygen-комментарием тройной слэш.
export const MAX_USERS = 100; // Инлайн после константы.

//! Doxygen-комментарий в стиле //! перед функцией.
function bangStyle(name) {
    // Внутренний комментарий не должен привязываться к следующей сущности.
    return name;
} // Хвостовой комментарий функции.

/**
 * @brief Обычная функция с блочным Doxygen.
 * @param value Входное значение.
 * @return Результат.
 */
function blockStyle(value) {
    return value;
}

// Первая строка обычного комментария.
// Вторая строка обычного комментария.
// Третья строка обычного комментария.
function multilinePlain() {
    return 1;
}

/* Обычный многострочный блочный комментарий.
   Вторая строка комментария. */
function multilineBlock() {
    return 2;
}

///< @brief Инлайн-Doxygen перед объявлением.
const afterLeadingDoxygen = 5;

// ==========================================
// Декоративный разделитель должен отбрасываться.
// ------------------------------------------
const afterSeparator = 6;

class CommentedJs {
    /**
     * @brief Конструктор.
     * @param name Имя.
     */
    constructor(name) {
        this.name = name; // Инлайн-комментарий поля.
    }

    // ==========================================
    // Метод с комментарием.
    get title() {
        return this.name;
    }

    set title(value) { // Комментарий внутри тела (не должен привязываться).
        this.name = value;
    }

    /// @brief Однострочный метод с телом.
    oneLine() { return this.name; } // Короткий инлайн.

    /**< Инлайн-комментарий перед методом. */
    afterLeadingInlineBlock() {
        return 0;
    }
}

/**/
function afterEmptyBlock() {
    return 0;
}
