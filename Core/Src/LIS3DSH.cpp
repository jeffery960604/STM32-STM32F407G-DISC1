#include "LIS3DSH.hpp"

LIS3DSH::LIS3DSH(SPI_HandleTypeDef *hspi, GPIO_TypeDef *csPort, uint16_t csPin)
    : _hspi(hspi), _csPort(csPort), _csPin(csPin) {}

bool LIS3DSH::init() {
  // Check connection
  uint8_t whoAmI = readRegister(REG_WHO_AM_I);
  if (whoAmI != WHO_AM_I_VALUE) {
    return false;
  }

  // Configuration:
  // CTRL_REG4 (0x20): 100Hz ODR, BDU enabled (0x60), all axes enabled (0x07) ->
  // 0x67
  writeRegister(REG_CTRL_REG4, 0x67);

  return true;
}

LIS3DSH::AccelData LIS3DSH::readAcceleration() {
  uint8_t buffer[6];
  readRegisters(REG_OUT_X_L, buffer, 6);

  int16_t rawX = (int16_t)((buffer[1] << 8) | buffer[0]);
  int16_t rawY = (int16_t)((buffer[3] << 8) | buffer[2]);
  int16_t rawZ = (int16_t)((buffer[5] << 8) | buffer[4]);

  // Sensitivity for +/- 2g is 0.061 mg/LSB
  AccelData data;
  data.x = rawX * 0.061f / 1000.0f;
  data.y = rawY * 0.061f / 1000.0f;
  data.z = rawZ * 0.061f / 1000.0f;

  return data;
}

void LIS3DSH::select() { HAL_GPIO_WritePin(_csPort, _csPin, GPIO_PIN_RESET); }

void LIS3DSH::deselect() { HAL_GPIO_WritePin(_csPort, _csPin, GPIO_PIN_SET); }

uint8_t LIS3DSH::readRegister(uint8_t reg) {
  uint8_t tx = reg | 0x80; // MSB is 1 for read
  uint8_t rx = 0;
  select();
  HAL_SPI_Transmit(_hspi, &tx, 1, HAL_MAX_DELAY);
  HAL_SPI_Receive(_hspi, &rx, 1, HAL_MAX_DELAY);
  deselect();
  return rx;
}

void LIS3DSH::writeRegister(uint8_t reg, uint8_t value) {
  uint8_t tx[2] = {reg, value}; // MSB is 0 for write
  select();
  HAL_SPI_Transmit(_hspi, tx, 2, HAL_MAX_DELAY);
  deselect();
}

void LIS3DSH::readRegisters(uint8_t reg, uint8_t *buffer, uint16_t len) {
  uint8_t tx = reg | 0x80;
  select();
  HAL_SPI_Transmit(_hspi, &tx, 1, HAL_MAX_DELAY);
  HAL_SPI_Receive(_hspi, buffer, len, HAL_MAX_DELAY);
  deselect();
}
