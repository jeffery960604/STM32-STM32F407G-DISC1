#ifndef LIS3DSH_HPP
#define LIS3DSH_HPP

#include "stm32f4xx_hal.h"
#include <stdint.h>

class LIS3DSH {
public:
  struct AccelData {
    float x;
    float y;
    float z;
  };

  LIS3DSH(SPI_HandleTypeDef *hspi, GPIO_TypeDef *csPort, uint16_t csPin);

  bool init();
  AccelData readAcceleration();

private:
  SPI_HandleTypeDef *_hspi;
  GPIO_TypeDef *_csPort;
  uint16_t _csPin;

  void select();
  void deselect();
  uint8_t readRegister(uint8_t reg);
  void writeRegister(uint8_t reg, uint8_t value);
  void readRegisters(uint8_t reg, uint8_t *buffer, uint16_t len);

  static constexpr uint8_t REG_WHO_AM_I = 0x0F;
  static constexpr uint8_t REG_CTRL_REG4 = 0x20;
  static constexpr uint8_t REG_OUT_X_L = 0x28;
  static constexpr uint8_t WHO_AM_I_VALUE = 0x3F;
};

#endif // LIS3DSH_HPP
