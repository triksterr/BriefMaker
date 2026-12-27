// @file js_structures.js
// Тестовые структуры JavaScript: классы, стрелочные функции, фабрики, экспорт.

/// @brief Экспортируемая константа.
export const VERSION = '1.0'; // Версия.

const helper = (a, b) => {
    return a + b;
}; // Конец helper.

const expression = function (x) {
    return x * 2;
};

/**
 * @brief Класс сервиса.
 */
export class Service {
    /** @brief Создаёт сервис. */
    constructor(prefix) {
        this.prefix = prefix; ///< Префикс.
    }

    /// @brief Геттер имени.
    get name() {
        return this.prefix;
    }

    /// @brief Сеттер имени.
    set name(value) {
        this.prefix = value;
    }

    /** @brief Статический метод версии. */
    static version() {
        return VERSION;
    }

    /** @brief Обычный метод. */
    run(value) {
        return this.prefix + value;
    }
}

/// @brief Фабрика объекта (Alpine-стиль).
function createStore(initial) {
    return {
        /** @brief Начальное значение. */
        value: initial,
        nested: {
            enabled: true,
            /** @brief Метод вложенного объекта. */
            toggle() {
                return !this.enabled;
            }
        },
        /// @brief Метод сброса.
        reset() {
            this.value = 0;
        },
        get doubled() {
            return this.value * 2;
        }
    };
}

/// @brief Экспортируемая функция.
export function exportedFunction(a) {
    return a;
}

export default class DefaultService {
    /// @brief Метод класса по умолчанию.
    ping() {
        return 'pong';
    }
}
