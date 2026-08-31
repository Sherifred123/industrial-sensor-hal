# Industrial Temperature Sensor Hardware Abstraction Layer (HAL)

A modular, decoupled **Sensor Driver Library** in Embedded C for industrial temperature instrumentation across **PIC18**, **STM32**, and **ESP32** microcontrollers.

---

## Supported Sensors & Protocols

| Sensor | Physical Interface | Resolution | Key Feature |
| :--- | :--- | :--- | :--- |
| **MAX6675** | SPI (Read-Only) | 0.25°C | Cold-junction compensated K-Thermocouple reader with open-sensor fault detection. |
| **DS18B20** | 1-Wire Bus | 0.0625°C | Multi-drop digital sensor with hardware 8-bit Dallas CRC verification. |
| **NTC 10K** | Analog ADC | Variable | Fast binary-search piecewise linear interpolation across calibrated LUT. |

---

## Running Unit Tests

```bash
make
```

---

## License
Released under the [MIT License](LICENSE). Designed by **Sherifred Singh**.
