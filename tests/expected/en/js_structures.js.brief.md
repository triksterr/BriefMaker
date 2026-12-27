File: js_structures.js

# Constant: const VERSION = '1.0';
Экспортируемая константа.
Версия.
Line: 5

# Function: helper(a, b) =>
Конец helper.
Lines: 7 - 9

# Function: expression(x)
Lines: 11 - 13

# Class: Service
Класс сервиса.
Lines: 18 - 43

## Method: Service.constructor(prefix)
Создаёт сервис.
Lines: 20 - 22

## Method: Service.get name()
Геттер имени.
Lines: 25 - 27

## Method: Service.set name(value)
Сеттер имени.
Lines: 30 - 32

## Method: Service.static version()
Статический метод версии.
Lines: 35 - 37

## Method: Service.run(value)
Обычный метод.
Lines: 40 - 42

# Function: function createStore(initial)
Фабрика объекта (Alpine-стиль).
Lines: 46 - 65

## Field: createStore.value = initial
Начальное значение.
Line: 49

## Field: createStore.nested = { enabled: true,
Lines: 50 - 56

## Field: createStore.nested.enabled = true
Line: 51

## Method: createStore.nested.toggle()
Метод вложенного объекта.
Lines: 53 - 55

## Method: createStore.reset()
Метод сброса.
Lines: 58 - 60

## Method (getter): createStore.doubled()
Lines: 61 - 63

# Function: function exportedFunction(a)
Экспортируемая функция.
Lines: 68 - 70

# Class: DefaultService
Lines: 72 - 77

## Method: DefaultService.ping()
Метод класса по умолчанию.
Lines: 74 - 76

