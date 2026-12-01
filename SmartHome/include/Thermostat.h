#ifndef THERMOSTAT_H
#define THERMOSTAT_H

#include "PoweredDevice.h"

/**
 * @class Thermostat
 * @brief Класс умного термостата.
 *
 * @details Наследуется от PoweredDevice и позволяет
 * управлять температурой и режимом работы устройства.
 */
class Thermostat : public PoweredDevice {
private:
    double temperature;///< Установленная температура.
    char mode[20];///< Режим работы термостата.
public:
    /**
     * @brief Создаёт термостат с заданными параметрами.
     * @param name Имя устройства.
     * @param power Потребляемая мощность в ваттах.
     * @param temperature Начальная температура.
     * @param mode Режим работы термостата.
     */
    Thermostat(const char* name, double power, double temperature, const char* mode);
    /**
     * @brief Создаёт копию другого термостата.
     * @param other Термостат, данные которого копируются.
     */
    Thermostat(const Thermostat& other);
    /**
     * @brief Оператор присваивания.
     * @param other Термостат, данные которого присваиваются.
     * @return Ссылка на текущий объект.
     */
    Thermostat& operator=(const Thermostat& other);
    /**
     * @brief Возвращает состояние термостата.
     * @return Строка с текущим состоянием устройства.
     */
    const char* getStatus() const override;
    /**
     * @brief Возвращает тип устройства.
     * @return Строка с названием типа устройства.
     */
    const char* getDeviceType() const override;
    /**
     * @brief Возвращает текущую потребляемую мощность.
     * @return Потребляемая мощность в ваттах.
     */
    double getPowerUsage() const override;
    /**
     * @brief Устанавливает температуру термостата.
     * @param value Новое значение температуры.
     */
    void setTemperature(double value);
    /**
     * @brief Возвращает установленную температуру.
     * @return Текущая температура.
     */
    double getTemperature() const;
};

#endif