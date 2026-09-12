/**
 * @file ds18b20.h
 * @brief DS18B20 1-Wire Digital Thermometer Driver.
 * @author Sherifred Singh
 */

#ifndef DS18B20_H
#define DS18B20_H

#ifdef __cplusplus
extern "C" {
#endif

#include "sensor_interface.h"

uint8_t ds18b20_calculate_crc8(const uint8_t *data, size_t length);
sensor_error_t ds18b20_parse_scratchpad(const uint8_t scratchpad[9], int16_t *temp_celsius_x10);

#ifdef __cplusplus
}
#endif

#endif /* DS18B20_H */
