// @file: factory.js
// @brief: Фабрика компонентов в стиле Alpine.js

/**
 * Фабрика компонента счётчика
 * Возвращает объект состояния и методов для Alpine.js
 * 
 * @returns {Object} Реактивное состояние + методы
 */
function counterComponent() {
    return {
        // ============ STATE ============
        
        /**
         * Текущее значение счётчика
         * @type {number}
         */
        count: 0,
        
        /**
         * Шаг инкремента
         * @type {number}
         */
        step: 1,
        
        /**
         * История изменений
         * @type {Array}
         */
        history: [],
        
        /**
         * Вложенные настройки
         */
        settings: {
            autoSave: false,
            maxHistory: 100,
            notifications: {
                enabled: true,
                sound: false
            }
        },
        
        // ============ GETTERS ============
        
        /**
         * Проверяет, является ли счётчик чётным
         * @type {boolean}
         */
        get isEven() {
            return this.count % 2 === 0;
        },
        
        /**
         * Возвращает последнее значение из истории
         * @type {number|null}
         */
        get lastValue() {
            return this.history.length > 0 
                ? this.history[this.history.length - 1] 
                : null;
        },
        
        // ============ METHODS ============
        
        /**
         * Увеличивает счётчик
         */
        increment() {
            this.history.push(this.count);
            this.count += this.step;
        },
        
        /**
         * Уменьшает счётчик
         */
        decrement() {
            this.history.push(this.count);
            this.count -= this.step;
        },
        
        /**
         * Сбрасывает счётчик
         * @param {number} [value=0] - Новое значение
         */
        reset(value = 0) {
            this.history.push(this.count);
            this.count = value;
        },
        
        /**
         * Устанавливает шаг
         * @param {number} newStep - Новый шаг
         */
        setStep(newStep) {
            if (newStep > 0) {
                this.step = newStep;
            }
        },
        
        /**
         * Инициализация компонента
         * Вызывается автоматически при монтировании
         */
        init() {
            console.log('Counter component initialized');
            this.count = 0;
            this.history = [];
        }
    };
}

export { counterComponent };