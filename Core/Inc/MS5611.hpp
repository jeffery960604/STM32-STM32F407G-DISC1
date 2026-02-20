#ifndef MS5611_HPP
#define MS5611_HPP

#include "stm32f4xx_hal.h"
#include <cmath>
#include <cstdint>

class MS5611 {
public:
    enum OSR {
        OSR_256 = 0,
        OSR_512 = 2,
        OSR_1024 = 4,
        OSR_2048 = 6,
        OSR_4096 = 8
    };

    /**
     * @brief Constructor
     * @param hi2c Pointer to I2C handle
     * @param address I2C address (default 0x77, can be 0x76)
     */
    MS5611(I2C_HandleTypeDef* hi2c, uint8_t address = 0x77);

    /**
     * @brief Initialize the sensor (Reset and read PROM)
     * @return true if successful
     */
    bool init();

    /**
     * @brief Read raw temperature and pressure, then calculate real values
     * @param osr Oversampling ratio
     */
    void read(OSR osr = OSR_4096);

    /**
     * @brief Get the latest pressure in mbar (hPa)
     */
    float getPressure() const;

    /**
     * @brief Get the latest temperature in Celsius
     */
    float getTemperature() const;

    /**
     * @brief Calculate altitude from current pressure
     * @param seaLevelPressure Pressure at sea level (default 1013.25 hPa)
     * @return Altitude in meters
     */
    float getAltitude(float seaLevelPressure = 1013.25f) const;

private:
    I2C_HandleTypeDef* _hi2c;
    uint8_t _address;

    // Calibration data
    uint16_t C[7]; // C1 to C6 (index 0 unused or used for consistency)

    // Raw values
    uint32_t D1; // Pressure
    uint32_t D2; // Temperature

    // Calculated values
    float _temperature;
    float _pressure;

    // Commands
    static constexpr uint8_t CMD_RESET = 0x1E;
    static constexpr uint8_t CMD_PROM_READ = 0xA0;
    static constexpr uint8_t CMD_ADC_READ = 0x00;
    static constexpr uint8_t CMD_CONV_D1 = 0x40;
    static constexpr uint8_t CMD_CONV_D2 = 0x50;

    bool reset();
    bool readPROM();
    uint32_t readADC(uint8_t cmd, OSR osr);
    void calculate();
    uint8_t crc4(uint16_t n_prom[]);
};

#endif // MS5611_HPP
