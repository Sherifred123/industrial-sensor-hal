/**
 * @file ntc_lut.c
 * @brief Piecewise Linear Interpolation for NTC Thermistors.
 * @author Sherifred Singh
 */

#include "ntc_lut.h"

static const ntc_lut_point_t NTC_10K_LUT[] = {
    { 950, -200 }, /* -20.0 C */
    { 880, -100 }, /* -10.0 C */
    { 790,    0 }, /*   0.0 C */
    { 670,  100 }, /*  10.0 C */
    { 512,  250 }, /*  25.0 C (Nominal 10k) */
    { 360,  400 }, /*  40.0 C */
    { 240,  600 }, /*  60.0 C */
    { 140,  800 }, /*  80.0 C */
    {  75, 1000 }  /* 100.0 C */
};

#define LUT_SIZE (sizeof(NTC_10K_LUT) / sizeof(NTC_10K_LUT[0]))

int16_t ntc_interpolate_temperature(uint16_t adc_reading) {
    if (adc_reading >= NTC_10K_LUT[0].adc_val) {
        return NTC_10K_LUT[0].temp_celsius_x10;
    }
    if (adc_reading <= NTC_10K_LUT[LUT_SIZE - 1].adc_val) {
        return NTC_10K_LUT[LUT_SIZE - 1].temp_celsius_x10;
    }

    /* Binary search segment */
    size_t low = 0;
    size_t high = LUT_SIZE - 1;

    while (high - low > 1) {
        size_t mid = (low + high) / 2;
        if (NTC_10K_LUT[mid].adc_val > adc_reading) {
            low = mid;
        } else {
            high = mid;
        }
    }

    /* Piecewise Linear Interpolation */
    int32_t x0 = NTC_10K_LUT[low].adc_val;
    int32_t x1 = NTC_10K_LUT[high].adc_val;
    int32_t y0 = NTC_10K_LUT[low].temp_celsius_x10;
    int32_t y1 = NTC_10K_LUT[high].temp_celsius_x10;

    int32_t interpolated = y0 + ((int32_t)(adc_reading - x0) * (y1 - y0)) / (x1 - x0);
    return (int16_t)interpolated;
}
