/**
 * @file max6675.h
 * @brief MAX6675 K-Type Thermocouple SPI Driver.
 * @author Sherifred Singh
 */

#ifndef MAX6675_H
#define MAX6675_H

#include "sensor_interface.h"

typedef struct {
    uint8_t spi_channel;
    uint8_t cs_pin;
} max6675_config_t;

extern const sensor_driver_ops_t max6675_driver_ops;

sensor_error_t max6675_parse_raw_data(uint16_t raw_spi_word, int16_t *temp_celsius_x10);

#endif /* MAX6675_H */
