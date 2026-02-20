#include "MS5611.hpp"
#include <cstdio>

MS5611::MS5611(I2C_HandleTypeDef* hi2c, uint8_t address)
    : _hi2c(hi2c), _address(address << 1), _temperature(0.0f), _pressure(0.0f) {
    // Note: HAL expects address shifted left by 1
}

bool MS5611::init() {
    if (!reset()) {
        return false;
    }
    HAL_Delay(100); // Wait for reload
    if (!readPROM()) {
        return false;
    }
    return true;
}

bool MS5611::reset() {
    uint8_t cmd = CMD_RESET;
    return HAL_I2C_Master_Transmit(_hi2c, _address, &cmd, 1, HAL_MAX_DELAY) == HAL_OK;
}

bool MS5611::readPROM() {
    uint8_t buffer[2];
    for (uint8_t i = 0; i < 8; i++) {
        uint8_t cmd = CMD_PROM_READ + (i * 2);
        if (HAL_I2C_Master_Transmit(_hi2c, _address, &cmd, 1, HAL_MAX_DELAY) != HAL_OK) {
            return false;
        }
        if (HAL_I2C_Master_Receive(_hi2c, _address, buffer, 2, HAL_MAX_DELAY) != HAL_OK) {
            return false;
        }
        // PROM is 16-bit words. C[0] is factory data (CRC), C[1]-C[6] are calibration
        // Note: MS5611 datasheet uses 1-based indexing for C (C1..C6)
        // We will store them in C[0]..C[7] but map logically.
        // Actually, let's map exactly as read to avoid confusion.
        // i=0 -> Factory Data / CRC
        // i=1 -> C1
        // ...
        // i=6 -> C6
        // i=7 -> CRC (optional check)
        if (i < 7) {
            C[i] = (buffer[0] << 8) | buffer[1];
        }
    }
    
    // Optional: Check CRC here if strictly needed.
    // For simple driver, assuming read is correct if I2C is OK.
    return true;
}

void MS5611::read(OSR osr) {
    D1 = readADC(CMD_CONV_D1, osr);
    D2 = readADC(CMD_CONV_D2, osr);
    calculate();
}

uint32_t MS5611::readADC(uint8_t cmd, OSR osr) {
    uint8_t command = cmd + osr;
    HAL_I2C_Master_Transmit(_hi2c, _address, &command, 1, HAL_MAX_DELAY);

    // Wait for conversion
    uint32_t delay = 1;
    switch (osr) {
        case OSR_256:  delay = 1; break;
        case OSR_512:  delay = 2; break;
        case OSR_1024: delay = 3; break;
        case OSR_2048: delay = 5; break;
        case OSR_4096: delay = 10; break;
    }
    HAL_Delay(delay);

    uint8_t readCmd = CMD_ADC_READ;
    HAL_I2C_Master_Transmit(_hi2c, _address, &readCmd, 1, HAL_MAX_DELAY);

    uint8_t buffer[3];
    if (HAL_I2C_Master_Receive(_hi2c, _address, buffer, 3, HAL_MAX_DELAY) == HAL_OK) {
        return ((uint32_t)buffer[0] << 16) | ((uint32_t)buffer[1] << 8) | buffer[2];
    }
    return 0;
}

void MS5611::calculate() {
    if (D1 == 0 || D2 == 0) return; // Invalid data

    // Difference between actual and reference temperature
    int64_t dT = (int64_t)D2 - ((int64_t)C[5] << 8);

    // Actual temperature (-40...85°C with 0.01°C resolution)
    int64_t TEMP = 2000 + ((dT * C[6]) >> 23);

    // Offset at actual temperature
    int64_t OFF = ((int64_t)C[2] << 16) + ((C[4] * dT) >> 7);

    // Sensitivity at actual temperature
    int64_t SENS = ((int64_t)C[1] << 15) + ((C[3] * dT) >> 8);

    // Second order temperature compensation
    if (TEMP < 2000) {
        int64_t T2 = (dT * dT) >> 31;
        int64_t OFF2 = (5 * (TEMP - 2000) * (TEMP - 2000)) >> 1;
        int64_t SENS2 = (5 * (TEMP - 2000) * (TEMP - 2000)) >> 2;

        if (TEMP < -1500) {
            OFF2 += 7 * (TEMP + 1500) * (TEMP + 1500);
            SENS2 += 11 * (TEMP + 1500) * (TEMP + 1500);
        }

        TEMP -= T2;
        OFF -= OFF2;
        SENS -= SENS2;
    }

    // Temperature compensated pressure
    int64_t P = (((D1 * SENS) >> 21) - OFF) >> 15;

    _temperature = (float)TEMP / 100.0f;
    _pressure = (float)P / 100.0f;
}

float MS5611::getPressure() const {
    return _pressure;
}

float MS5611::getTemperature() const {
    return _temperature;
}

float MS5611::getAltitude(float seaLevelPressure) const {
    // Altitude = 44330 * (1 - (p/p0)^(1/5.255))
    return 44330.0f * (1.0f - powf(_pressure / seaLevelPressure, 0.190295f));
}
