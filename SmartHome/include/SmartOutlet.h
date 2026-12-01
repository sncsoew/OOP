#ifndef SMARTOUTLET_H
#define SMARTOUTLET_H

#include "PoweredDevice.h"
#include "ISensor.h"

/**
 * @class SmartOutlet
 * @brief Класс умной электрической розетки.
 *
 * @details Наследуется от PoweredDevice и ISensor.
 * Позволяет получать информацию о состоянии розетки,
 * контролировать потребляемую мощность и измерять напряжение.
 */
class SmartOutlet : public PoweredDevice, public ISensor {
private:
    double voltage;///< Текущее напряжение розетки.
public:
    /**
     * @brief Создаёт умную розетку с заданными параметрами.
     * @param name Имя устройства.
     * @param power Потребляемая мощность в ваттах.
     * @param voltage Напряжение розетки.
     */
    SmartOutlet(const char* name, double power,double voltage);
    /**
     * @brief Создаёт копию другой умной розетки.
     * @param other Объект, данные которого копируются.
     */
    SmartOutlet(const SmartOutlet& other);
    /**
     * @brief Оператор присваивания.
     * @param other Объект, данные которого присваиваются.
     * @return Ссылка на текущий объект.
     */
    SmartOutlet& operator=(const SmartOutlet& other);
    /**
     * @brief Возвращает текущее напряжение розетки.
     * @return Текущее напряжение.
     *
     * @details Реализует метод интерфейса ISensor.
     */
    double getCurrentVoltage() const override;
    /**
     * @brief Возвращает состояние розетки.
     * @return "ON", если устройство включено, иначе "OFF".
     */
    const char* getStatus() const override;
    /**
     * @brief Возвращает тип устройства.
     * @return Строка "SmartOutlet".
     */
    const char* getDeviceType() const override;
    /**
     * @brief Возвращает текущую потребляемую мощность.
     * @return Потребляемая мощность в ваттах.
     */
    double getPowerUsage() const override;
};

#endif