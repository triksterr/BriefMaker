// @file: engine.cpp
// @brief: Игровой движок

#pragma once

// ==========================================
// МАКРОСЫ
// ==========================================

/**
 * @brief Макрос для логирования
 * @param msg Сообщение для вывода
 */
#define LOG(msg) std::cout << "[LOG] " << msg << std::endl

/**
 * @brief Макрос для проверки ошибок
 */
#define CHECK_ERROR(expr) if (!(expr)) { throw std::runtime_error(#expr); }

namespace Engine {

// ==========================================
// TYPEDEF И USING
// ==========================================

/**
 * @brief Псевдоним для вектора строк
 */
using StringList = std::vector<std::string>;

/**
 * @brief Псевдоним для callback-функции
 */
typedef void (*Callback)(int);

/**
 * @brief Класс игрового движка
 */
class GameEngine {
public:
    /**
     * @brief Инициализация движка
     * @param width Ширина окна
     * @param height Высота окна
     */
    static bool initialize(int width, int height) {
        LOG("Initializing engine...");
        s_width = width;
        s_height = height;
        return true;
    }
    
    /**
     * @brief Запуск главного цикла
     */
    void run() {
        while (m_running) {
            update();
            render();
        }
    }
    
    /**
     * @brief Остановка движка
     */
    void stop() { m_running = false; }
    
private:
    void update() { /* ... */ }
    void render() { /* ... */ }
    
    bool m_running = true;
    static int s_width;
    static int s_height;
};

} // namespace Engine