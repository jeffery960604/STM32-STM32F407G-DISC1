# STM32F407 Discovery Sensor Suite (C++)

A high-performance C++ implementation for interfacing with onboard and external sensors on the STM32F407G-DISC1 (Discovery) platform. This project uses the STM32 HAL (Hardware Abstraction Layer) and follows modern C++ practices.

## 🚀 Overview

This repository contains robust, object-oriented drivers for:
- **LIS3DSH**: Onboard high-performance 3-axis accelerometer (via SPI).
- **MS5611**: High-resolution barometric pressure and temperature sensor (ideal for altimeters).

## 🛠 Features

- **Modern C++ Design**: Fully encapsulated sensor classes with hardware injection (handles/pins).
- **Formatted Debug Output**: Integrated `printf` redirection to UART for real-time telemetry.
- **Efficient Communication**: Protocol-optimized SPI/I2C implementations using HAL.
- **Clean Architecture**: Separation of concerns between driver logic and application code.

## 📂 Project Structure

```text
Core/
├── Inc/
│   ├── main.h            # Global defines and hardware handles
│   ├── LIS3DSH.hpp       # Accel driver header
│   └── MS5611.hpp        # Barometer driver header
└── Src/
    ├── main.cpp          # Application entry point & sensor loop
    ├── LIS3DSH.cpp       # Accel implementation
    └── MS5611.cpp       # Barometer implementation
```

## 🔧 Hardware Connection (STM32F407 Discovery)

| Sensor | Interface | Pins (Default) |
| :--- | :--- | :--- |
| **LIS3DSH** | SPI1 | PE3 (CS), PA5 (SCK), PA6 (MISO), PA7 (MOSI) |
| **MS5611** | I2C/SPI | User-defined (supports generic peripheral handles) |
| **Debug Console** | UART2 | PA2 (TX), PA3 (RX) @ 115200 bps |

## ⚙️ Configuration

Ensure the following macros are defined in your toolchain (e.g., `c_cpp_properties.json`):
- `USE_HAL_DRIVER`
- `STM32F407xx`

## 📝 License

Distributed under the MIT License. See `LICENSE` for more information.
