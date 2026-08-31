/**
 * @file max6675.c
 * @brief Implementation of MAX6675 SPI reader.
 * @author Sherifred Singh
 */

#include "max6675.h"
#include <stddef.h>

sensor_error_t max6675_parse_raw_data(uint16_t raw_spi_word, int16_t *temp_celsius_x10) {
    if (!temp_celsius_x10) return SENSOR_ERR_NULL_PTR;

    /* Bit D2 is thermocouple input bit (1 = Open/Disconnected) */
    if (raw_spi_word & 0x0004) {
        return SENSOR_ERR_DISCONNECTED;
    }

    /* Bits D14..D3 contain 12-bit temperature (0.25°C resolution) */
    uint16_t raw_temp = (raw_spi_word >> 3) & 0x0FFF;

    /* Convert to 0.1°C resolution (multiply by 2.5) */
    *temp_celsius_x10 = (int16_t)((raw_temp * 10) / 4);

    return SENSOR_OK;
}
