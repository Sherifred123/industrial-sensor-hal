/**
 * @file sensor_interface.h
 * @brief Unified Object-Oriented Sensor Interface in Embedded C.
 * @author Sherifred Singh
 */

#ifndef SENSOR_INTERFACE_H
#define SENSOR_INTERFACE_H

#include <stdint.h>
#include <stdbool.h>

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

static inline sensor_error_t sensor_init(sensor_dev_t *dev) {
    if (!dev || !dev->ops || !dev->ops->init) return SENSOR_ERR_NULL_PTR;
    return dev->ops->init(dev);
}

static inline sensor_error_t sensor_read_temp(sensor_dev_t *dev, int16_t *temp_out) {
    if (!dev || !dev->ops || !dev->ops->read_temp_celsius_x10) return SENSOR_ERR_NULL_PTR;
    return dev->ops->read_temp_celsius_x10(dev, temp_out);
}

#endif /* SENSOR_INTERFACE_H */
/* Industrial Decoupled Sensor HAL - Thread-Safe & Abstracted Device Driver Ops */
