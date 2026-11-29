// @file: legacy.cpp
// @brief: Устаревший код (должен быть проигнорирован)

#include <iostream>

/**
 * @deprecated Эта функция устарела
 */
void oldFunction() {
    std::cout << "This should be ignored!" << std::endl;
}

class LegacyClass {
public:
    void doSomething() {}
};