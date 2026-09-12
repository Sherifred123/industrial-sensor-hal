/**
 * @file ntc_lut.h
 * @brief NTC Thermistor ADC Look-Up Table with Linear Interpolation.
 * @author Sherifred Singh
 */

#ifndef NTC_LUT_H
#define NTC_LUT_H

#ifdef __cplusplus
extern "C" {
#endif

#include "sensor_interface.h"

typedef struct {
    uint16_t adc_val;
    int16_t temp_celsius_x10;
} ntc_lut_point_t;

int16_t ntc_interpolate_temperature(uint16_t adc_reading);

#ifdef __cplusplus
}
#endif

#endif /* NTC_LUT_H */
