#include "PoweredDevice.h"

/**
 * @brief Общее количество потреблённой энергии всеми устройствами.
 *
 * Изначально значение равно нулю.
 */
double PoweredDevice::totalEnergyKWh = 0.0;

/**
 * @brief Создаёт устройство с заданным именем и потребляемой мощностью.
 * @param n Имя устройства.
 * @param power Потребляемая мощность в ваттах.
 */
PoweredDevice::PoweredDevice(const char* n, double power) 
    : SmartDevice(n), powerConsumption(power) {
}
/**
 * @brief Создаёт копию другого устройства.
 * @param other Устройство, данные которого копируются.
 */
PoweredDevice::PoweredDevice(const PoweredDevice& other)
    : SmartDevice(other), powerConsumption(other.powerConsumption){

}
/**
 * @brief Оператор присваивания.
 * @param other Устройство, данные которого присваиваются.
 * @return Ссылка на текущий объект.
 *
 * @details Сначала копирует данные базового класса SmartDevice,
 * затем копирует потребляемую мощность.
 */
PoweredDevice& PoweredDevice::operator=(const PoweredDevice& other){
    if (this != &other) {
        SmartDevice::operator=(other);
        powerConsumption = other.powerConsumption;
    }
    return *this;
}
/**
 * @brief Уничтожает объект PoweredDevice.
 */
PoweredDevice::~PoweredDevice() {}

/**
 * @brief Включает устройство.
 *
 * @details Если устройство было выключено, оно включается,
 * а его мощность добавляется к общему счётчику энергии
 * в киловатт-часах.
 */
void PoweredDevice::turnOn() {
    if (!isOn) {
        isOn = true;
        totalEnergyKWh += powerConsumption / 1000.0;
    }
}

/**
 * @brief Выключает устройство.
 *
 * @details Устанавливает состояние устройства в выключенное.
 */

void PoweredDevice::turnOff() {
    isOn = false;
}

/**
 * @brief Возвращает текущее состояние устройства.
 * @return Строка "ON", если устройство включено, иначе "OFF".
 */
const char* PoweredDevice::getStatus() const {
    return isOn ? "ON" : "OFF";
}

/**
 * @brief Возвращает тип устройства.
 * @return Строка "PoweredDevice".
 */
const char* PoweredDevice::getDeviceType() const {
    return "PoweredDevice";
}

/**
 * @brief Возвращает текущую потребляемую мощность.
 * @return Мощность в ваттах, если устройство включено, иначе 0.
 */
double PoweredDevice::getPowerUsage() const {
    return isOn ? powerConsumption : 0.0;
}

/**
 * @brief Возвращает общее количество потреблённой энергии.
 * @return Общее значение энергии в киловатт-часах.
 */
double PoweredDevice::getTotalEnergyConsumed() {
    return totalEnergyKWh;
}
/**
 * @brief Сбрасывает общий счётчик потреблённой энергии.
 *
 * @details Устанавливает значение totalEnergyKWh равным нулю.
 */
void PoweredDevice::resetTotalEnergyConsumed() {
    totalEnergyKWh = 0.0;
}