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



#endif