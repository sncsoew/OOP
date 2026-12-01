#include "LightBulb.h"
#include <cstring>
#include <stdexcept>

/**
 * @brief Создаёт умную лампочку с заданными параметрами.
 * @param n Имя устройства.
 * @param power Потребляемая мощность в ваттах.
 * @param b Начальная яркость в процентах.
 * @param c Цвет лампочки.
 *
 * @details Сначала вызывается конструктор базового класса,
 * затем устанавливается яркость и копируется цвет.
 */
LightBulb::LightBulb(const char* n, double power, int b, const char* c) : PoweredDevice(n, power), brightness(b) {
    setBrightness(b);
    strncpy(color, c, 29);
    color[29] = '\0';
}

/**
 * @brief Создаёт копию другой лампочки.
 * @param other Лампочка, данные которой копируются.
 */
LightBulb::LightBulb(const LightBulb& other) : PoweredDevice(other), brightness(other.brightness) {
    strcpy(color, other.color);
}

/**
 * @brief Оператор присваивания.
 * @param other Лампочка, данные которой присваиваются.
 * @return Ссылка на текущий объект.
 *
 * @details Копирует данные базового класса, яркость и цвет.
 */
LightBulb& LightBulb::operator=(const LightBulb& other) {
    if (this != &other) {
        PoweredDevice::operator=(other);

        brightness = other.brightness;
        strcpy(color, other.color);
    }

    return *this;
}

/**
 * @brief Возвращает состояние лампочки.
 * @return "ON", если лампочка включена, иначе "OFF".
 */
const char* LightBulb::getStatus() const {
    return isOn ? "ON" : "OFF";
}

/**
 * @brief Возвращает тип устройства.
 * @return Строка "LightBulb".
 */
const char* LightBulb::getDeviceType() const {
    return "LightBulb";
}

/**
 * @brief Возвращает текущую потребляемую мощность лампочки.
 * @return Мощность с учётом яркости в ваттах.
 *
 * @details Если лампочка выключена, возвращает 0.
 * Если включена, мощность рассчитывается пропорционально яркости.
 */
double LightBulb::getPowerUsage() const {
    return isOn ? powerConsumption * brightness / 100.0 : 0.0;
}

/**
 * @brief Устанавливает яркость лампочки.
 * @param b Новое значение яркости в процентах.
 * @exception std::out_of_range Если значение меньше 0 или больше 100.
 */
void LightBulb::setBrightness(int b) {
    if (b < 0 || b > 100) {
        throw std::out_of_range("Brightness must be from 0 to 100");
    }

    brightness = b;
}

/**
 * @brief Возвращает текущую яркость лампочки.
 * @return Яркость в процентах.
 */
int LightBulb::getBrightness() const {
    return brightness;
}