/**
 * @file ds18b20.c
 * @brief Implementation of DS18B20 1-Wire Protocol Parser.
 * @author Sherifred Singh
 */

#include "ds18b20.h"

uint8_t ds18b20_calculate_crc8(const uint8_t *data, size_t length) {
    uint8_t crc = 0;
    for (size_t i = 0; i < length; i++) {
        uint8_t byte = data[i];
        for (uint8_t bit = 0; bit < 8; bit++) {
            uint8_t mix = (crc ^ byte) & 0x01;
            crc >>= 1;
            if (mix) {
                crc ^= 0x8C; /* Dallas 1-Wire polynomial */
            }
            byte >>= 1;
        }
    }
    return crc;
}

sensor_error_t ds18b20_parse_scratchpad(const uint8_t scratchpad[9], int16_t *temp_celsius_x10) {
    if (!scratchpad || !temp_celsius_x10) return SENSOR_ERR_NULL_PTR;

    /* Validate Dallas 8-bit CRC across first 8 bytes */
    if (ds18b20_calculate_crc8(scratchpad, 8) != scratchpad[8]) {
        return SENSOR_ERR_CRC;
    }

    /* Bytes 0 & 1 contain 12-bit signed two's complement temperature */
    int16_t raw = (int16_t)((scratchpad[1] << 8) | scratchpad[0]);

    /* Resolution is 0.0625°C per LSB -> Scale to 0.1°C */
    *temp_celsius_x10 = (int16_t)((raw * 10) / 16);

    return SENSOR_OK;
}
