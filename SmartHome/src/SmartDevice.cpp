#include "SmartDevice.h"
#include <cstring>

/**
 * @brief Конструктор базового класса.
 *
 * Создаёт устройство с указанным именем.
 * При создании устройство находится в выключенном состоянии.
 *
 * @param n Имя устройства.
 */
SmartDevice::SmartDevice(const char* n) : isOn(false) {
    strncpy(name, n, 49);
    name[49] = '\0';
}

/**
 * @brief Конструктор копирования.
 *
 * Копирует имя и состояние другого устройства.
 *
 * @param other Объект SmartDevice, данные которого копируются.
 */
SmartDevice::SmartDevice(const SmartDevice& other) : isOn(other.isOn) {
    strcpy(name, other.name);
}

/**
 * @brief Оператор присваивания.
 *
 * Копирует имя и состояние другого устройства,
 * если присваивание выполняется не самому себе.
 *
 * @param other Объект SmartDevice для копирования.
 * @return Ссылка на текущий объект.
 */
SmartDevice& SmartDevice::operator=(const SmartDevice& other) {
    if (this != &other){
        strcpy(name, other.name);
        isOn = other.isOn;
    }
     return *this;
}

/**
 * @brief Виртуальный деструктор.
 *
 * Вызывается при уничтожении объекта SmartDevice
 * или объекта производного класса.
 */
SmartDevice::~SmartDevice() {}

/**
 * @brief Возвращает тип устройства по умолчанию.
 *
 * @return Строка "SmartDevice".
 *
 * @details Производные классы могут переопределять этот метод,
 * возвращая собственное название типа устройства.
 */
const char* SmartDevice::getDeviceType() const {
    return "SmartDevice";
}

/**
 * @brief Возвращает имя устройства.
 *
 * @return Имя устройства в виде C-строки.
 */
const char* SmartDevice::getName() const{
    return name;
}

/**
 * @brief Выводит информацию об устройстве в поток.
 *
 * Выводит тип устройства, его имя и текущее состояние.
 *
 * @param out Поток вывода.
 * @param device Объект устройства.
 * @return Ссылка на поток вывода.
 */
std::ostream& operator<<(std::ostream& out, const SmartDevice& device) {
    out << device.getDeviceType()
        << " " << device.getName()
        << " Status: " << device.getStatus();
    return out;
}