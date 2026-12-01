#include "Thermostat.h"
#include <cstring>
#include <stdexcept>

/**
 * @brief Создаёт термостат с заданными параметрами.
 * @param n Имя устройства.
 * @param power Потребляемая мощность в ваттах.
 * @param temp Начальная температура.
 * @param m Режим работы термостата.
 *
 * @details Температура устанавливается через setTemperature(),
 * а режим копируется в массив mode.
 */
Thermostat::Thermostat(const char* n, double power, double temp, const char* m)
    : PoweredDevice(n, power), temperature(temp) {
    
    setTemperature(temp);
    strncpy(mode, m, 19);
    mode[19] = '\0';
}

/**
 * @brief Создаёт копию другого термостата.
 * @param other Термостат, данные которого копируются.
 */
Thermostat::Thermostat(const Thermostat& other)
    : PoweredDevice(other), temperature(other.temperature) {
    
    strcpy(mode, other.mode);
}

/**
 * @brief Оператор присваивания.
 * @param other Термостат, данные которого присваиваются.
 * @return Ссылка на текущий объект.
 *
 * @details Копирует данные базового класса, температуру и режим.
 */
Thermostat& Thermostat::operator=(const Thermostat& other) {
    if (this != &other){
        PoweredDevice::operator=(other);
        temperature = other.temperature;
        strcpy(mode, other.mode);
    }
    return *this;
}
/**
 * @brief Возвращает состояние термостата.
 * @return "ON", если термостат включён, иначе "OFF".
 */
const char* Thermostat::getStatus() const {
    return isOn ? "ON" : "OFF";
}
/**
 * @brief Возвращает тип устройства.
 * @return Строка "Thermostat".
 */
const char* Thermostat::getDeviceType() const {
    return "Thermostat";
}
/**
 * @brief Возвращает текущую потребляемую мощность термостата.
 * @return Мощность в ваттах, если устройство включено, иначе 0.
 */
double Thermostat::getPowerUsage() const {
    return isOn ? powerConsumption : 0.0;
}

/**
 * @brief Устанавливает температуру термостата.
 * @param t Новое значение температуры.
 * @exception std::out_of_range Если температура меньше 5 или больше 35.
 */
void Thermostat::setTemperature(double t) {
    if (t < 5 || t > 35) {
        throw std::out_of_range("Temperature must be from 5 to 35");
    }

    temperature = t;
}

/**
 * @brief Возвращает установленную температуру.
 * @return Температура термостата.
 */
double Thermostat::getTemperature() const {
    return temperature;
}