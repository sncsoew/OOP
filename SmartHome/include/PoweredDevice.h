#ifndef POWEREDDEVICE_H
#define POWEREDDEVICE_H

#include "SmartDevice.h"

/**
 * @class PoweredDevice
 * @brief Промежуточный класс устройств с электропитанием.
 *
 * Наследуется от SmartDevice.
 * Добавляет информацию о мощности устройства
 * и общий статический счётчик потреблённой энергии.
 *
 * @details Класс используется как базовый для LightBulb,
 * Thermostat и SmartOutlet.
 */
class PoweredDevice : public SmartDevice {
protected:
    double powerConsumption;///< Потребляемая мощность устройства в ваттах.
public:
    static double totalEnergyKWh;///< Общая потреблённая энергия в кВт·ч.
    /**
     * @brief Создаёт устройство с электропитанием.
     * @param name Имя устройства.
     * @param power Мощность устройства в ваттах.
     */
    PoweredDevice(const char* name, double power);
    /**
     * @brief Конструктор копирования.
     * @param other Объект PoweredDevice для копирования.
     */
    PoweredDevice(const PoweredDevice& other);
    /**
     * @brief Оператор присваивания.
     * @param other Объект PoweredDevice для копирования.
     * @return Ссылка на текущий объект.
     */
    PoweredDevice& operator=(const PoweredDevice& other);
    /**
     * @brief Виртуальный деструктор.
     */
    virtual ~PoweredDevice();
    /**
     * @brief Включает устройство.
     *
     * Изменяет состояние устройства и добавляет
     * потреблённую энергию в общий счётчик.
     */
    void turnOn() override;
    /**
     * @brief Выключает устройство.
     *
     * Изменяет состояние устройства на выключенное.
     */
    void turnOff() override;
    /**
     * @brief Возвращает состояние устройства.
     * @return Строка с информацией о состоянии устройства.
     */
    const char* getStatus() const override;
    /**
     * @brief Возвращает тип устройства.
     * @return Название типа устройства.
     */
    const char* getDeviceType() const override;
    /**
     * @brief Возвращает потребляемую мощность.
     * @return Мощность устройства в ваттах.
     */
    virtual double getPowerUsage() const;
    /**
     * @brief Возвращает общее потребление энергии.
     * @return Общее потребление энергии в кВт·ч.
     */
    static double getTotalEnergyConsumed();
    /**
     * @brief Сбрасывает общий счётчик потреблённой энергии.
     *
     * Устанавливает значение totalEnergyKWh равным нулю.
     */
    static void resetTotalEnergyConsumed();
};

#endif