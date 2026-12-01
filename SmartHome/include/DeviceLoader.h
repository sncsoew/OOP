#ifndef DEVICELOADER_H
#define DEVICELOADER_H

#include "SmartDevice.h"

/**
 * @brief Загружает устройства из текстового файла.
 *
 * @param fileName Имя файла для загрузки устройств.
 * @param devices Массив указателей для сохранения устройств.
 * @param maxCount Максимальное количество устройств.
 *
 * @return Количество загруженных устройств.
 * @retval -1 Если файл не удалось открыть.
 */
int loadDevices(const char* fileName,
                SmartDevice* devices[],
                int maxCount);

#endif
