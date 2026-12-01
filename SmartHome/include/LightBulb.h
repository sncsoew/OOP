#ifndef LIGHTBULB_H
#define LIGHTBULB_H

#include "PoweredDevice.h"

/**
 * @class LightBulb
 * @brief Класс умной лампочки.
 *
 * @details Наследуется от PoweredDevice и добавляет
 * возможность задавать яркость и цвет освещения.
 */
class LightBulb : public PoweredDevice {
private:
    int brightness;  ///< Яркость лампочки.
    char color[30];///< Цвет лампочки.

public:
    /**
     * @brief Создаёт лампочку с заданными параметрами.
     * @param name Имя устройства.
     * @param power Потребляемая мощность в ваттах.
     * @param brightness Начальная яркость.
     * @param color Цвет лампочки.
     */
    LightBulb(const char* name, double power, int brightness, const char* color);
    /**
     * @brief Создаёт копию другой лампочки.
     * @param other Лампочка, данные которой копируются.
     */
    LightBulb(const LightBulb& other);
    /**
     * @brief Оператор присваивания.
     * @param other Лампочка, данные которой присваиваются.
     * @return Ссылка на текущий объект.
     */
    LightBulb& operator=(const LightBulb& other);
    /**
     * @brief Возвращает состояние лампочки.
     * @return Строка с текущим состоянием лампочки.
     */
    const char* getStatus() const override;
    /**
     * @brief Возвращает тип устройства.
     * @return Строка с названием типа устройства.
     */
    const char* getDeviceType() const override;
    /**
     * @brief Возвращает текущую потребляемую мощность лампочки.
     * @return Потребляемая мощность в ваттах.
     */
    double getPowerUsage() const override;
    /**
     * @brief Устанавливает яркость лампочки.
     * @param value Новое значение яркости.
     */
    void setBrightness(int value);
    /**
     * @brief Возвращает текущую яркость лампочки.
     * @return Значение яркости.
     */
    int getBrightness() const;
};

#endif