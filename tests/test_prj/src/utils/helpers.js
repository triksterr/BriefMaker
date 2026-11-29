// @file: helpers.js
// @brief: Вспомогательные утилиты

/**
 * Класс для работы с конфигурацией
 * @class
 */
class ConfigManager {
    /**
     * Создает экземпляр ConfigManager
     * @param {Object} defaults - Настройки по умолчанию
     */
    constructor(defaults = {}) {
        this._config = { ...defaults };
        this._listeners = [];
    }
    
    /**
     * Получает значение по ключу
     * @param {string} key - Ключ конфигурации
     * @returns {*} Значение
     */
    get(key) {
        return this._config[key];
    }
    
    /**
     * Устанавливает значение
     * @param {string} key - Ключ
     * @param {*} value - Значение
     */
    set(key, value) {
        this._config[key] = value;
        this._notifyListeners(key, value);
    }
    
    // ==========================================
    // ГЕТТЕРЫ И СЕТТЕРЫ
    // ==========================================
    
    /**
     * Получает все настройки
     * @type {Object}
     */
    get config() {
        return { ...this._config };
    }
    
    /**
     * Устанавливает все настройки
     * @param {Object} newConfig - Новые настройки
     */
    set config(newConfig) {
        this._config = { ...newConfig };
        this._notifyAll();
    }
    
    /**
     * Получает количество настроек
     * @type {number}
     */
    get size() {
        return Object.keys(this._config).length;
    }
    
    // ==========================================
    // ASYNC МЕТОДЫ
    // ==========================================
    
    /**
     * Загружает конфигурацию из файла
     * @async
     * @param {string} path - Путь к файлу
     * @returns {Promise<void>}
     */
    async loadFromFile(path) {
        const data = await fetch(path);
        this._config = await data.json();
    }
    
    /**
     * Сохраняет конфигурацию в файл
     * @async
     * @param {string} path - Путь к файлу
     */
    async saveToFile(path) {
        await fetch(path, {
            method: 'POST',
            body: JSON.stringify(this._config)
        });
    }
    
    // ==========================================
    // ПРИВАТНЫЕ МЕТОДЫ
    // ==========================================
    
    _notifyListeners(key, value) {
        this._listeners.forEach(cb => cb(key, value));
    }
    
    _notifyAll() {
        Object.entries(this._config).forEach(([k, v]) => {
            this._notifyListeners(k, v);
        });
    }
}

export default ConfigManager;