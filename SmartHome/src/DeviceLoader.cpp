#include "DeviceLoader.h"
#include "LightBulb.h"
#include "Thermostat.h"
#include "SmartOutlet.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>


/**
 * @brief Загружает устройства из текстового файла.
 *
 * @details Считывает файл построчно, определяет тип каждого устройства
 * и создаёт соответствующий объект (LightBulb, Thermostat или SmartOutlet).
 *
 * Строки, начинающиеся с символа '#', а также пустые строки пропускаются.
 * Данные должны быть разделены символом ';'.
 *
 * @param fileName Имя файла для загрузки устройств.
 * @param devices Массив указателей для сохранения созданных устройств.
 * @param maxCount Максимальное количество устройств для загрузки.
 *
 * @return Количество успешно загруженных устройств.
 * @retval -1 Если файл не удалось открыть.
 *
 * @note Некорректные строки и строки с неизвестным типом устройства
 * пропускаются.
 *
 * @warning Память для объектов выделяется с помощью new.
 * После использования устройств необходимо освободить выделенную память.
 */

#include "DeviceLoader.h"
#include "LightBulb.h"
#include "Thermostat.h"
#include "SmartOutlet.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

int loadDevices(const char* fileName,
                SmartDevice* devices[],
                int maxCount) {

    FILE* file = fopen(fileName, "r");

    if (file == nullptr) {
        return -1;
    }

    char line[256];
    int count = 0;

    while (fgets(line, sizeof(line), file) && count < maxCount) {

        if (line[0] == '#' || line[0] == '\n' || line[0] == '\r') {
            continue;
        }

        char type[30], name[50], a[30], b[50];
        double power;

        if (sscanf(line, "%29[^|]|%49[^|]|%lf|%29[^|]|%49[^\r\n]",
                   type, name, &power, a, b) != 5) {
            continue;
        }

        if (strcmp(type, "BULB") == 0) {
            devices[count++] =
                new LightBulb(name, power, atoi(a), b);
        }
        else if (strcmp(type, "THERMOSTAT") == 0) {
            devices[count++] =
                new Thermostat(name, power, atof(a), b);
        }
        else if (strcmp(type, "OUTLET") == 0) {
            devices[count++] =
                new SmartOutlet(name, power, atof(a));
        }
    }

    fclose(file);

    return count;
}
