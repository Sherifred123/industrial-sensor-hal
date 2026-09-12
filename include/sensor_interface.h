/**
 * @file sensor_interface.h
 * @brief Unified Object-Oriented Sensor Interface in Embedded C.
 * @author Sherifred Singh
 */

#ifndef SENSOR_INTERFACE_H
#define SENSOR_INTERFACE_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

typedef enum {
    SENSOR_OK = 0,
    SENSOR_ERR_TIMEOUT,
    SENSOR_ERR_CRC,
    SENSOR_ERR_DISCONNECTED,
    SENSOR_ERR_OUT_OF_RANGE,
    SENSOR_ERR_NULL_PTR
} sensor_error_t;

typedef struct sensor_dev_s sensor_dev_t;

typedef struct {
    sensor_error_t (*init)(sensor_dev_t *dev);
    sensor_error_t (*read_temp_celsius_x10)(sensor_dev_t *dev, int16_t *temp_out);
} sensor_driver_ops_t;

struct sensor_dev_s {
    const char *name;
    const sensor_driver_ops_t *ops;
    void *hardware_config;
};

#ifdef __cplusplus
}
#endif

#endif /* SENSOR_INTERFACE_H */
