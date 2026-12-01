#ifndef SMARTDEVICE_H
#define SMARTDEVICE_H

#include <iostream>

/**
 * @class SmartDevice
 * @brief Абстрактный базовый класс умного устройства.
 *
 * Хранит имя устройства и его состояние.
 * Определяет общий интерфейс для управления устройствами.
 *
 * @note Класс является абстрактным из-за чисто виртуальных функций.
 */

class SmartDevice {
protected:
    char name[50];///< Название устройства.
    bool isOn;///< Состояние устройства: включено или выключено.
public:
    /**
     * @brief Создаёт устройство с заданным именем.
     * @param name Имя устройства.
     */
    SmartDevice(const char* name);
    /**
     * @brief Конструктор копирования.
     * @param other Объект SmartDevice, данные которого копируются.
     */
    SmartDevice(const SmartDevice& other);
    /**
     * @brief Оператор присваивания.
     * @param other Объект SmartDevice для копирования.
     * @return Ссылка на текущий объект.
     */
    SmartDevice& operator=(const SmartDevice& other);
    /**
     * @brief Виртуальный деструктор.
     *
     * Обеспечивает корректное удаление объектов
     * производных классов через указатель SmartDevice.
     */
    virtual ~SmartDevice();
    /**
     * @brief Включает устройство.
     *
     * Чисто виртуальная функция, реализуемая
     * в производных классах.
     */
    virtual void turnOn() = 0;
    /**
     * @brief Выключает устройство.
     *
     * Чисто виртуальная функция, реализуемая
     * в производных классах.
     */
    virtual void turnOff() = 0;
    /**
     * @brief Возвращает информацию о состоянии устройства.
     * @return Строка с информацией о состоянии устройства.
     */
    virtual const char* getStatus() const = 0;
    /**
     * @brief Возвращает тип устройства.
     * @return Строка с названием типа устройства.
     *
     * @details Имеет реализацию по умолчанию в базовом классе.
     * Может переопределяться в производных классах.
     */
    virtual const char* getDeviceType() const;
    /**
     * @brief Возвращает имя устройства.
     * @return Имя устройства.
     */
    const char* getName() const;
    /**
     * @brief Дружественная функция вывода информации об устройстве.
     *
     * @param out Поток вывода.
     * @param device Объект устройства.
     * @return Ссылка на поток вывода.
     */
    friend std::ostream& operator<<(
        std::ostream& out,
        const SmartDevice& device
    );
};

#endif
