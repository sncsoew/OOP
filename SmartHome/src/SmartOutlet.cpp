#include "SmartOutlet.h"

/**
 * @brief Создаёт умную розетку с заданными параметрами.
 * @param n Имя устройства.
 * @param power Потребляемая мощность в ваттах.
 * @param v Напряжение розетки.
 *
 * @details Вызывает конструктор базового класса PoweredDevice
 * и инициализирует напряжение розетки.
 */
SmartOutlet::SmartOutlet(const char* n, double power, double v)
    : PoweredDevice(n, power), voltage(v) {
}

/**
 * @brief Создаёт копию другой умной розетки.
 * @param other Объект, данные которого копируются.
 *
 * @details Копирует данные базового класса и напряжение.
 */
SmartOutlet::SmartOutlet(const SmartOutlet& other)
    : PoweredDevice(other), voltage(other.voltage) {
}

/**
 * @brief Оператор присваивания.
 * @param other Объект, данные которого присваиваются.
 * @return Ссылка на текущий объект.
 *
 * @details Проверяет самоприсваивание, затем копирует
 * данные базового класса и значение напряжения.
 */
SmartOutlet& SmartOutlet::operator=(const SmartOutlet& other) {
    if(this != &other){
        PoweredDevice::operator=(other);
        voltage = other.voltage;
    }

    return * this;
}

/**
 * @brief Возвращает текущее напряжение розетки.
 * @return Значение напряжения.
 *
 * @details Реализует метод getCurrentVoltage()
 * интерфейса ISensor.
 */
double SmartOutlet::getCurrentVoltage() const {
    return voltage;
}

/**
 * @brief Возвращает текущее состояние розетки.
 * @return "ON", если розетка включена, иначе "OFF".
 */
const char* SmartOutlet::getStatus() const {
    return isOn ? "ON" : "OFF";
}

/**
 * @brief Возвращает тип устройства.
 * @return Строка "SmartOutlet".
 */
const char* SmartOutlet::getDeviceType() const {
    return "SmartOutlet";
}

/**
 * @brief Возвращает текущую потребляемую мощность.
 * @return Потребляемая мощность в ваттах, если розетка включена,
 * иначе 0.0.
 */
double SmartOutlet::getPowerUsage() const {
    return isOn ? powerConsumption : 0.0;
}