Файл: ctor_initializers.h

# Класс: app::BaseService
Базовый интерфейс сервиса.
Стр: 11 - 20

## Метод: app::BaseService::virtual ~BaseService() = default;
Виртуальный деструктор.
Стр: 15

## Метод: app::BaseService::virtual int compute() const noexcept = 0;
Вычисляет значение.
Возвращает: Результат.
Стр: 19

# Класс: app::Service
Сервис с конструктором и списком инициализации.
Стр: 23 - 47

## Метод: app::Service::Service(int value, bool flag);
Конструктор со списком инициализации.
value: Значение.
flag: Флаг.
Стр: 29

## Метод: app::Service::Service() = default;
Конструктор по умолчанию.
Стр: 32

## Метод: app::Service::Service(const Service&) = delete;
Копирующий конструктор удалён.
Стр: 35

## Метод: app::Service::Service& operator=(const Service&) = delete;
Оператор присваивания удалён.
Стр: 38

## Метод: app::Service::int compute() const noexcept override;
Вычисляет значение.
Возвращает: Результат.
Стр: 42

## Поле: app::Service::int m_value = 0;
Значение.
Стр: 45

## Поле: app::Service::bool m_flag = false;
Флаг.
Стр: 46

# Класс: app::CallbackHolder
Класс с лямбда-инициализатором в конструкторе.
Стр: 50 - 60

## Метод: app::CallbackHolder::explicit CallbackHolder(int seed);
Конструктор с лямбдой в списке инициализации.
seed: Начальное значение.
Стр: 55

## Поле: app::CallbackHolder::int m_seed = 0;
Начальное значение.
Стр: 58

## Поле: app::CallbackHolder::std::function<void(int)> m_callback;
Колбэк.
Стр: 59

