#ifndef SENSOR_READINGS_H
#define SENSOR_READINGS_H

#include <iostream>
#include <array>
#include <cstdint>
#include <type_traits>
#include <stdexcept>
#include <cstddef>

/**
 * @class SensorReadings
 * @brief Шаблонный класс для хранения показаний датчика в скользящем окне.
 *
 * Класс хранит последние WindowSize показаний датчика.
 * Поддерживает добавление и получение показаний, а также
 * подсчёт количества активных объектов данного типа.
 *
 * @tparam T Тип данных показаний датчика. Должен быть арифметическим.
 * @tparam WindowSize Максимальное количество показаний в окне.
 *
 * @warning WindowSize должен быть больше нуля.
 * @note Для типа T разрешены только арифметические типы данных.
 */
template <typename T, std::size_t WindowSize>
class SensorReadings {
    static_assert(std::is_arithmetic<T>::value,
        "Only arithmetic types are allowed!");

    static_assert(WindowSize > 0,
        "WindowSize must be greater than zero!");

private:
    std::array<T, WindowSize> data{};///< Массив для хранения показаний датчика
    std::size_t count = 0;           ///< Текущее количество записанных показаний
    std::size_t next = 0;            ///< Индекс следующей позиции для записи

    inline static std::size_t totalSensorsActive = 0;

public:

    /**
     * @brief Конструктор по умолчанию.
     *
     * Создаёт пустое окно показаний и увеличивает счётчик активных объектов.
     */
    SensorReadings() {
        totalSensorsActive++;
    }

    /**
     * @brief Конструктор копирования.
     * @param other Объект, данные которого необходимо скопировать.
     *
     * Копирует показания, количество элементов и индекс следующей записи.
     * Увеличивает счётчик активных объектов.
     */
    SensorReadings(const SensorReadings& other)
        : data(other.data),
          count(other.count),
          next(other.next) {
        totalSensorsActive++;
    }

    /**
     * @brief Оператор присваивания копированием.
     * @param other Объект, данные которого необходимо присвоить.
     * @return Ссылка на текущий объект.
     *
     * Копирует содержимое другого объекта без изменения счётчика активных объектов.
     */
    SensorReadings& operator=(const SensorReadings& other) {
        if (this != &other) {
            data = other.data;
            count = other.count;
            next = other.next;
        }
        return *this;
    }

    /**
     * @brief Деструктор.
     *
     * Уменьшает счётчик активных объектов при уничтожении датчика.
     */
    ~SensorReadings() {
        totalSensorsActive--;
    }

    /**
     * @brief Дружественная шаблонная функция добавления показаний.
     * @tparam U Тип данных показания.
     * @tparam W Размер скользящего окна.
     * @param sensor Объект датчика, в который добавляется показание.
     * @param value Новое показание датчика.
     *
     * Предоставляет функции addReading доступ к закрытым полям класса.
     */
    template <typename U, std::size_t W>
    friend void addReading(SensorReadings<U, W>& sensor, U value);

    /**
     * @brief Получает количество записанных показаний.
     * @return Количество элементов в скользящем окне.
     */
    std::size_t size() const {
        return count;
    }

    /**
     * @brief Получает показание по указанному индексу.
     * @param index Индекс показания в порядке от самого старого к новому.
     * @return Значение показания датчика.
     * @exception std::out_of_range Если индекс выходит за границы записанных показаний.
     *
     * Учитывает циклическое расположение элементов в буфере.
     */
    T get(std::size_t index) const {
        if (index >= count)
            throw std::out_of_range("Invalid index");

        std::size_t oldest = (count == WindowSize) ? next : 0;

        return data[(oldest + index) % WindowSize];
    }

    /**
     * @brief Возвращает количество активных объектов данного типа.
     * @return Количество существующих объектов SensorReadings.
     */
    static std::size_t getTotalSensorsActive() {
        return totalSensorsActive;
    }
};


/**
 * @class SensorReadings<bool, WindowSize>
 * @brief Специализация класса SensorReadings для хранения логических показаний.
 *
 * @details
 * Данная специализация хранит последние WindowSize логических показаний
 * датчика с использованием битовой упаковки. Каждое значение занимает
 * один бит, что позволяет экономить память по сравнению с обычным массивом bool.
 *
 * При добавлении новых показаний старые значения автоматически вытесняются
 * из скользящего окна.
 *
 * @tparam WindowSize Максимальное количество показаний в окне.
 *
 * @warning Размер окна WindowSize должен быть больше нуля.
 * @note Для хранения показаний используется массив байтов uint8_t.
 */
template <std::size_t WindowSize>
class SensorReadings<bool, WindowSize> {
    /// Проверка того, что размер скользящего окна больше нуля.
    static_assert(WindowSize > 0,
        "WindowSize must be greater than zero!");

private:
    /// Количество байтов, необходимых для хранения WindowSize битов.
    static constexpr std::size_t ByteCount =
        (WindowSize + 7) / 8;

    std::array<std::uint8_t, ByteCount> bits{};///< Массив для битового хранения показаний.
    std::size_t count = 0;                     ///< Текущее количество записанных показаний.
    std::size_t next = 0;                      ///< Индекс позиции для следующего показания.

    inline static std::size_t totalSensorsActive = 0;///< Количество активных логических датчиков.
    /**
     * @brief Записывает логическое значение в указанный бит.
     *
     * @param index Индекс бита для изменения.
     * @param value Значение, которое необходимо записать.
     *
     * @details
     * Если value равно true, соответствующий бит устанавливается в 1.
     * Если value равно false, бит сбрасывается в 0.
     */
    void setBit(std::size_t index, bool value) {
        std::size_t byteIndex = index / 8;
        std::size_t bitIndex = index % 8;

        std::uint8_t mask = 1u << bitIndex;

        if (value)
            bits[byteIndex] |= mask;
        else
            bits[byteIndex] &= ~mask;
    }

    /**
     * @brief Получает значение указанного бита.
     *
     * @param index Индекс бита.
     *
     * @return true, если бит установлен в 1, иначе false.
     */
    bool getBit(std::size_t index) const {
        return (bits[index / 8] & (1u << (index % 8))) != 0;
    }

public:
    /**
     * @brief Создаёт новый объект логического датчика.
     *
     * @details
     * Все показания изначально равны false.
     * При создании объекта счётчик активных датчиков увеличивается.
     */
    SensorReadings() {
        totalSensorsActive++;
    }
    /**
     * @brief Создаёт копию другого логического датчика.
     *
     * @param other Объект, данные которого копируются.
     *
     * @details
     * Копируются битовый массив, количество записанных показаний
     * и индекс следующей позиции. Счётчик активных датчиков увеличивается.
     */
    SensorReadings(const SensorReadings& other)
        : bits(other.bits),
          count(other.count),
          next(other.next) {
        totalSensorsActive++;
    }

    /**
     * @brief Оператор копирующего присваивания.
     *
     * @param other Объект, данные которого присваиваются текущему объекту.
     *
     * @return Ссылка на текущий объект.
     *
     * @details
     * Копирует содержимое битового массива и служебные индексы.
     * Счётчик активных датчиков при присваивании не изменяется.
     */
    SensorReadings& operator=(const SensorReadings& other) {
        if (this != &other) {
            bits = other.bits;
            count = other.count;
            next = other.next;
        }
        return *this;
    }

    /**
     * @brief Уничтожает объект логического датчика.
     *
     * @details Уменьшает счётчик активных датчиков на единицу.
     */
    ~SensorReadings() {
        totalSensorsActive--;
    }
    
    /**
     * @brief Дружественная шаблонная функция добавления показания.
     *
     * @tparam W Размер скользящего окна.
     * @param sensor Датчик, в который добавляется показание.
     * @param value Новое логическое показание.
     *
     * @details
     * Функция имеет доступ к закрытым полям класса и добавляет
     * новое значение в скользящее окно с использованием битовой упаковки.
     */
    template <std::size_t W>
    friend void addReading(SensorReadings<bool, W>& sensor, bool value);
    
    /**
     * @brief Возвращает количество показаний, хранящихся в окне.
     *
     * @return Текущее количество записанных показаний.
     */
    std::size_t size() const {
        return count;
    }

    /**
     * @brief Получает показание по его логическому индексу.
     *
     * @param index Индекс показания в порядке от самого старого к самому новому.
     *
     * @return Логическое значение выбранного показания.
     *
     * @throws std::out_of_range Если индекс выходит за пределы записанных показаний.
     *
     * @details
     * При заполненном окне учитывается циклический порядок хранения данных,
     * чтобы показания возвращались от самого старого к самому новому.
     */

    bool get(std::size_t index) const {
        if (index >= count)
            throw std::out_of_range("Invalid index");

        std::size_t oldest = (count == WindowSize) ? next : 0;

        return getBit((oldest + index) % WindowSize);
    }
    /**
     * @brief Возвращает количество активных логических датчиков.
     *
     * @return Количество существующих объектов SensorReadings<bool, WindowSize>.
     *
     * @note Счётчик является статическим и общим для объектов
     * с одинаковыми параметрами шаблона.
     */
    static std::size_t getTotalSensorsActive() {
        return totalSensorsActive;
    }
};

/**
 * @brief Добавляет новое показание в скользящее окно датчика.
 *
 * @tparam T Тип данных показания.
 * @tparam W Размер скользящего окна.
 * @param sensor Датчик, в который добавляется показание.
 * @param value Новое показание.
 *
 * @details
 * Записывает значение в текущую позицию массива и перемещает индекс
 * следующей записи. Если окно заполнено, новые показания заменяют старые.
 *
 * @note Функция предназначена для обычных арифметических типов.
 */
template <typename T, std::size_t W>
void addReading(SensorReadings<T, W>& sensor, T value) {
    sensor.data[sensor.next] = value;

    sensor.next = (sensor.next + 1) % W;

    if (sensor.count < W)
        sensor.count++;
}

/**
 * @brief Добавляет логическое показание в скользящее окно датчика.
 *
 * @tparam W Размер скользящего окна.
 * @param sensor Логический датчик, в который добавляется показание.
 * @param value Новое логическое показание.
 *
 * @details
 * Записывает значение в битовый массив с помощью битовой упаковки.
 * После записи индекс следующей позиции перемещается циклически.
 * Если окно заполнено, самое старое показание вытесняется.
 *
 * @note Данная перегрузка предназначена для специализации
 * SensorReadings<bool, W>.
 */
template <std::size_t W>
void addReading(SensorReadings<bool, W>& sensor, bool value) {
    sensor.setBit(sensor.next, value);

    sensor.next = (sensor.next + 1) % W;

    if (sensor.count < W)
        sensor.count++;
}

/**
 * @brief Вычисляет скользящее среднее показаний датчика.
 *
 * @tparam T Тип хранимых показаний.
 * @tparam W Размер скользящего окна.
 * @param sensor Константная ссылка на датчик.
 *
 * @return Среднее арифметическое показаний в окне.
 *
 * @details
 * Суммирует все показания, хранящиеся в текущем окне, и делит сумму
 * на количество показаний. Значения преобразуются к типу double.
 *
 * @note Для логических показаний true рассматривается как 1,
 * а false — как 0.
 * @note Если окно пустое, функция возвращает 0.0.
 */
template <typename T, std::size_t W>
double computeMovingAverage(const SensorReadings<T, W>& sensor) {
    if (sensor.size() == 0)
        return 0.0;

    double sum = 0;

    for (std::size_t i = 0; i < sensor.size(); i++)
        sum += static_cast<double>(sensor.get(i));

    return sum / sensor.size();
}

/**
 * @brief Выводит показания датчика в консоль.
 *
 * @tparam T Тип хранимых показаний.
 * @tparam W Размер скользящего окна.
 * @param sensor Константная ссылка на датчик.
 *
 * @details
 * Выводит все показания в квадратных скобках в порядке
 * от самого старого к самому новому.
 *
 * @note Данная версия используется для обычных типов данных.
 */
template <typename T, std::size_t W>
void printReadings(const SensorReadings<T, W>& sensor) {
    std::cout << "[ ";

    for (std::size_t i = 0; i < sensor.size(); i++) {
        std::cout << sensor.get(i) << " ";
    }

    std::cout << "]";
}

/**
 * @brief Выводит логические показания датчика в консоль.
 *
 * @tparam W Размер скользящего окна.
 * @param sensor Константная ссылка на логический датчик.
 *
 * @details
 * Выводит показания в квадратных скобках, представляя значения
 * в текстовом виде: true или false.
 *
 * @note Данная перегрузка предназначена для SensorReadings<bool, W>.
 */
template <std::size_t W>
void printReadings(const SensorReadings<bool, W>& sensor) {
    std::cout << "[ ";

    for (std::size_t i = 0; i < sensor.size(); i++) {
        std::cout << (sensor.get(i) ? "true" : "false") << " ";
    }

    std::cout << "]";
}

#endif