#include <iostream>
#include <fstream>
#include <array>
#include <iomanip>
#include "SensorReadings.h"

int main() {
    const std::size_t WINDOW_SIZE = 5;
    const std::size_t SENSOR_COUNT = 10;

    std::array<SensorReadings<double, WINDOW_SIZE>,
               SENSOR_COUNT> sensors;


    std::ifstream file("sensor_data.txt");

    if (!file.is_open()) {
        std::cout << "Error opening sensor_data.txt!" << std::endl;
        return 1;
    }


    for (std::size_t i = 0; i < SENSOR_COUNT; i++) {
        for (std::size_t j = 0; j < WINDOW_SIZE; j++) {
            double value;

            if (!(file >> value)) {
                std::cout << "Error reading sensor data!" << std::endl;
                return 1;
            }

            addReading(sensors[i], value);
        }
    }

    file.close();

    std::cout << std::fixed << std::setprecision(2);

    std::cout << "===== SENSOR READINGS =====\n\n";


    for (std::size_t i = 0; i < SENSOR_COUNT; i++) {
        std::cout << "Sensor " << i + 1 << ": ";

        printReadings(sensors[i]);

        std::cout << "\nMoving average: "
                  << computeMovingAverage(sensors[i]);

        std::cout << "\n\n";
    }


    std::cout << "Active numeric sensors: "
              << SensorReadings<double, WINDOW_SIZE>::
                 getTotalSensorsActive() << "\n";


    SensorReadings<bool, WINDOW_SIZE> motionSensor;

    addReading(motionSensor, true);
    addReading(motionSensor, false);
    addReading(motionSensor, true);
    addReading(motionSensor, true);
    addReading(motionSensor, false);
    addReading(motionSensor, true);

    std::cout << "\nBoolean sensor: ";

    printReadings(motionSensor);

    std::cout << "\nMoving average: "
              << computeMovingAverage(motionSensor);

    std::cout << "\nActive boolean sensors: "
              << SensorReadings<bool, WINDOW_SIZE>::
                 getTotalSensorsActive() << "\n";

    return 0;
}
