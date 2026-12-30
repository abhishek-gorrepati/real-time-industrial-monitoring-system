/*
 * Real-Time Industrial Monitoring System
 *
 * ARM + FreeRTOS firmware structure for monitoring 8-12 industrial
 * sensors over CAN and UART. Board-specific drivers implement the
 * platform hooks declared below; the monitoring logic stays portable.
 */

#include "FreeRTOS.h"
#include "queue.h"
#include "task.h"

#include "sensor_monitor.h"

#define SENSOR_COUNT          12U
#define SENSOR_QUEUE_LENGTH   24U
#define STALE_AFTER_MS        1000U

/* Implemented by the board support package (BSP). */
extern void board_init(void);
extern bool can_receive(sensor_reading_t *reading);
extern bool uart_receive(sensor_reading_t *reading);
extern void alert_publish(const sensor_reading_t *reading,
                          sensor_status_t status);
extern void telemetry_publish(const sensor_reading_t *reading);

static QueueHandle_t g_sensor_queue;

static void acquisition_task(void *argument)
{
    sensor_reading_t reading;
    (void)argument;

    for (;;) {
        if (can_receive(&reading) || uart_receive(&reading)) {
            reading.last_update_ms =
                (uint32_t)(xTaskGetTickCount() * portTICK_PERIOD_MS);
            (void)xQueueSend(g_sensor_queue, &reading, pdMS_TO_TICKS(10));
        }
        vTaskDelay(pdMS_TO_TICKS(5));
    }
}

static void processing_task(void *argument)
{
    sensor_reading_t reading;
    (void)argument;

    for (;;) {
        if (xQueueReceive(g_sensor_queue, &reading, portMAX_DELAY) == pdPASS) {
            uint32_t now_ms =
                (uint32_t)(xTaskGetTickCount() * portTICK_PERIOD_MS);
            sensor_status_t status =
                sensor_monitor_evaluate(&reading, now_ms, STALE_AFTER_MS);

            (void)sensor_monitor_update(&reading);
            if (status == SENSOR_OK) {
                telemetry_publish(&reading);
            } else {
                alert_publish(&reading, status);
            }
        }
    }
}

int main(void)
{
    board_init();

    if (!sensor_monitor_init(SENSOR_COUNT)) {
        for (;;) {
        }
    }

    g_sensor_queue = xQueueCreate(SENSOR_QUEUE_LENGTH,
                                  sizeof(sensor_reading_t));
    if (g_sensor_queue == NULL) {
        for (;;) {
        }
    }

    (void)xTaskCreate(acquisition_task, "acquire", 512, NULL, 3, NULL);
    (void)xTaskCreate(processing_task, "process", 512, NULL, 2, NULL);

    vTaskStartScheduler();

    for (;;) {
    }
}
