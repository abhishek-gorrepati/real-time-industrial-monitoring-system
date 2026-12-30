#ifndef SENSOR_MONITOR_H
#define SENSOR_MONITOR_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The deployment monitors 8-12 industrial sensors. */
#define SENSOR_MONITOR_MIN_SENSORS 8U
#define SENSOR_MONITOR_MAX_SENSORS 12U

typedef enum {
    SENSOR_TEMPERATURE = 0,
    SENSOR_PRESSURE,
    SENSOR_VIBRATION,
    SENSOR_CURRENT,
    SENSOR_VOLTAGE
} sensor_type_t;

typedef enum {
    TRANSPORT_CAN = 0,
    TRANSPORT_UART
} transport_t;

typedef enum {
    SENSOR_OK = 0,
    SENSOR_OUT_OF_RANGE,
    SENSOR_STALE,
    SENSOR_COMMUNICATION_FAULT
} sensor_status_t;

typedef struct {
    uint8_t id;
    sensor_type_t type;
    transport_t transport;
    float value;
    float low_limit;
    float high_limit;
    uint32_t last_update_ms;
    sensor_status_t status;
} sensor_reading_t;

bool sensor_monitor_init(uint8_t sensor_count);
bool sensor_monitor_update(const sensor_reading_t *reading);
sensor_status_t sensor_monitor_evaluate(const sensor_reading_t *reading,
                                        uint32_t now_ms,
                                        uint32_t stale_after_ms);
uint8_t sensor_monitor_active_count(void);

#ifdef __cplusplus
}
#endif

#endif /* SENSOR_MONITOR_H */
