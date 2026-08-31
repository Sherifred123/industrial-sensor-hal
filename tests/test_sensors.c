/**
 * @file test_sensors.c
 * @brief Unit tests for Industrial Sensor HAL.
 * @author Sherifred Singh
 */

#include <stdio.h>
#include <assert.h>
#include "max6675.h"
#include "ds18b20.h"
#include "ntc_lut.h"

void test_max6675(void) {
    printf("[TEST] MAX6675 Thermocouple Decoding & Fault Bit... ");
    int16_t temp = 0;

    /* Simulated SPI Word: 100.00°C -> raw 400 (0x0190) -> shifted << 3 = 0x0C80 */
    assert(max6675_parse_raw_data(0x0C80, &temp) == SENSOR_OK);
    assert(temp == 1000); /* 100.0 C */

    /* Open Thermocouple Disconnect (Bit 2 set: 0x0004) */
    assert(max6675_parse_raw_data(0x0004, &temp) == SENSOR_ERR_DISCONNECTED);

    printf("PASSED [OK]\n");
}

void test_ds18b20(void) {
    printf("[TEST] DS18B20 Scratchpad Parsing & Dallas CRC8... ");
    int16_t temp = 0;

    /* Real 25.0625°C raw scratchpad packet with valid CRC8 (0x6C) */
    uint8_t valid_packet[9] = { 0x91, 0x01, 0x4B, 0x46, 0x7F, 0xFF, 0x0C, 0x10, 0x6C };
    assert(ds18b20_parse_scratchpad(valid_packet, &temp) == SENSOR_OK);
    assert(temp == 250); /* 25.0 C */

    /* Corrupted CRC */
    uint8_t corrupt_packet[9] = { 0x91, 0x01, 0x4B, 0x46, 0x7F, 0xFF, 0x0C, 0x10, 0x00 };
    assert(ds18b20_parse_scratchpad(corrupt_packet, &temp) == SENSOR_ERR_CRC);

    printf("PASSED [OK]\n");
}

void test_ntc_lut(void) {
    printf("[TEST] NTC ADC LUT Linear Interpolation... ");
    
    /* Exact 25.0 C point (ADC 512) */
    assert(ntc_interpolate_temperature(512) == 250);

    /* Mid-point interpolation between 25C (512) and 40C (360) -> ADC 436 */
    int16_t mid_temp = ntc_interpolate_temperature(436);
    assert(mid_temp >= 320 && mid_temp <= 330);

    printf("PASSED [OK]\n");
}

int main(void) {
    printf("\n=======================================================\n");
    printf(" 🚀 Industrial Sensor Driver HAL -- Unit Test Suite\n");
    printf("=======================================================\n\n");

    test_max6675();
    test_ds18b20();
    test_ntc_lut();

    printf("\n=======================================================\n");
    printf(" 🎉 ALL SENSOR DRIVER TESTS PASSED! (3/3)\n");
    printf("=======================================================\n\n");

    return 0;
}
