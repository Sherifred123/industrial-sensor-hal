/**
 * @file max6675.h
 * @brief MAX6675 K-Type Thermocouple SPI Driver.
 * @author Sherifred Singh
 */

#ifndef MAX6675_H
#define MAX6675_H

#ifdef __cplusplus
extern "C" {
#endif

#include "sensor_interface.h"

typedef struct {
    uint8_t spi_channel;
    uint8_t cs_pin;
} max6675_config_t;

sensor_error_t max6675_parse_raw_data(uint16_t raw_spi_word, int16_t *temp_celsius_x10);

#ifdef __cplusplus
}
#endif

#endif /* MAX6675_H */
