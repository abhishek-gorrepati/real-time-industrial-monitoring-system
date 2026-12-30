#include "sensor_monitor.h"

#include <stddef.h>
#include <string.h>

static sensor_reading_t g_readings[SENSOR_MONITOR_MAX_SENSORS];
static uint8_t g_sensor_count;

bool sensor_monitor_init(uint8_t sensor_count)
{
    if (sensor_count < SENSOR_MONITOR_MIN_SENSORS ||
        sensor_count > SENSOR_MONITOR_MAX_SENSORS) {
        return false;
    }

    memset(g_readings, 0, sizeof(g_readings));
    g_sensor_count = sensor_count;
    return true;
}

bool sensor_monitor_update(const sensor_reading_t *reading)
{
    if (reading == NULL || reading->id >= g_sensor_count) {
        return false;
    }

    g_readings[reading->id] = *reading;
    return true;
}

sensor_status_t sensor_monitor_evaluate(const sensor_reading_t *reading,
                                        uint32_t now_ms,
                                        uint32_t stale_after_ms)
{
    if (reading == NULL) {
        return SENSOR_COMMUNICATION_FAULT;
    }

    if ((uint32_t)(now_ms - reading->last_update_ms) > stale_after_ms) {
        return SENSOR_STALE;
    }

    if (reading->value < reading->low_limit ||
        reading->value > reading->high_limit) {
        return SENSOR_OUT_OF_RANGE;
    }

    return SENSOR_OK;
}

uint8_t sensor_monitor_active_count(void)
{
    return g_sensor_count;
}
