// @file: main.cpp
// @brief: Главный модуль приложения

#include <string>
#include <vector>

namespace MyApp {

/**
 * @brief Класс для управления пользователями
 * @details Хранит список пользователей и предоставляет методы для работы с ними
 */
class UserManager {
public:
    // ==========================================
    // КОНСТРУКТОРЫ
    // ==========================================
    
    /**
     * @brief Конструктор по умолчанию
     */
    UserManager() : m_maxUsers(100) {}
    
    /**
     * @brief Конструктор с параметром
     * @param maxUsers Максимальное количество пользователей
     */
    explicit UserManager(int maxUsers) : m_maxUsers(maxUsers) {}
    
    // ==========================================
    // ПУБЛИЧНЫЕ МЕТОДЫ
    // ==========================================
    
    /**
     * @brief Добавляет нового пользователя
     * @param name Имя пользователя
     * @param age Возраст пользователя
     * @return true если успешно, false если достигнут лимит
     */
    bool addUser(const std::string& name, int age) {
        if (m_users.size() >= m_maxUsers) return false;
        m_users.push_back({name, age});
        return true;
    }
    
    /**
     * @brief Получает пользователя по индексу
     * @param index Индекс пользователя
     * @return Ссылка на пользователя
     * @throws std::out_of_range если индекс невалидный
     */
    const User& getUser(size_t index) const {
        return m_users.at(index);
    }
    
    /**
     * @brief Возвращает количество пользователей
     * @return Количество пользователей в системе
     */
    size_t getCount() const { return m_users.size(); }
    
private:
    struct User {
        std::string name;
        int age;
    };
    
    std::vector<User> m_users;
    int m_maxUsers;
};

} // namespace MyApp