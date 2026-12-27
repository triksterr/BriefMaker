File: ctor_initializers.h

# Class: app::BaseService
Базовый интерфейс сервиса.
Lines: 11 - 20

## Method: app::BaseService::virtual ~BaseService() = default;
Виртуальный деструктор.
Line: 15

## Method: app::BaseService::virtual int compute() const noexcept = 0;
Вычисляет значение.
Returns: Результат.
Line: 19

# Class: app::Service
Сервис с конструктором и списком инициализации.
Lines: 23 - 47

## Method: app::Service::Service(int value, bool flag);
Конструктор со списком инициализации.
value: Значение.
flag: Флаг.
Line: 29

## Method: app::Service::Service() = default;
Конструктор по умолчанию.
Line: 32

## Method: app::Service::Service(const Service&) = delete;
Копирующий конструктор удалён.
Line: 35

## Method: app::Service::Service& operator=(const Service&) = delete;
Оператор присваивания удалён.
Line: 38

## Method: app::Service::int compute() const noexcept override;
Вычисляет значение.
Returns: Результат.
Line: 42

## Field: app::Service::int m_value = 0;
Значение.
Line: 45

## Field: app::Service::bool m_flag = false;
Флаг.
Line: 46

# Class: app::CallbackHolder
Класс с лямбда-инициализатором в конструкторе.
Lines: 50 - 60

## Method: app::CallbackHolder::explicit CallbackHolder(int seed);
Конструктор с лямбдой в списке инициализации.
seed: Начальное значение.
Line: 55

## Field: app::CallbackHolder::int m_seed = 0;
Начальное значение.
Line: 58

## Field: app::CallbackHolder::std::function<void(int)> m_callback;
Колбэк.
Line: 59

