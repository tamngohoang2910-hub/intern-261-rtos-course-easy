/* Week 4 / Ex3 -- CPU%/stack HWM measurement + worst-case load generator.
 * Native FreeRTOS API only.
 */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "FreeRTOS.h"
#include "task.h"

#include "main.h"
#include "params.h"
#include "measure_task.h"
extern TaskHandle_t sensor_task_handle;
extern TaskHandle_t process_task_handle;
extern TaskHandle_t logger_handle;
extern UART_HandleTypeDef huart2;
void measure_timer_init(void)
{
    /* TODO 1: identical DWT enable sequence as week3/ex4
     *         runtime_stats_timer_init() -- if that task already exists in
     *         this project, call it directly instead of duplicating. */
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;


    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

uint32_t measure_timer_value(void)
{
    /* TODO 2: return DWT->CYCCNT, same as week3/ex4. */
    return DWT->CYCCNT;
}

void measure_task(void *argument)
{
    (void)argument;
    static char buf[512];
    static char output[512];
    for (;;) {
        /* TODO 3: vTaskGetRunTimeStats(buf) -> print over UART.
         *
         * TODO 4: for every task handle you created in week4/ex2/app_main.c,
         *         print uxTaskGetStackHighWaterMark(handle) * sizeof(StackType_t)
         *         in bytes -- that is the margin left, not the stack used. */
        memset(buf, 0, sizeof(buf));

        vTaskGetRunTimeStats(buf);

        HAL_UART_Transmit(&huart2, (uint8_t *)"\r\n===== CPU RUNTIME STATS =====\r\n",
                          strlen("\r\n===== CPU RUNTIME STATS =====\r\n"), HAL_MAX_DELAY);
        HAL_UART_Transmit(&huart2,
                          (uint8_t *)output,
                          strlen(output),
                          HAL_MAX_DELAY);

        HAL_UART_Transmit(&huart2,
                          (uint8_t *)buf,
                          strlen(buf),
                          HAL_MAX_DELAY);
                          uint32_t sensor_margin =
            uxTaskGetStackHighWaterMark(sensor_task_handle)
            * sizeof(StackType_t);

        uint32_t process_margin =
            uxTaskGetStackHighWaterMark(process_task_handle)
            * sizeof(StackType_t);

        uint32_t logger_margin =
            uxTaskGetStackHighWaterMark(logger_handle)
            * sizeof(StackType_t);

        snprintf(output, sizeof(output),
                 "\r\n===== STACK MARGIN =====\r\n"
                 "Sensor : %lu bytes\r\n"
                 "Process: %lu bytes\r\n"
                 "Logger : %lu bytes\r\n",
                 (unsigned long)sensor_margin,
                 (unsigned long)process_margin,
                 (unsigned long)logger_margin);

        HAL_UART_Transmit(&huart2,
                          (uint8_t *)output,
                          strlen(output),
                          HAL_MAX_DELAY);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void noise_task(void *argument)
{
    (void)argument;
    volatile uint32_t counter = 0;
    for (;;) {
        /* TODO 5: tight busy-loop (no vTaskDelay) sized to steal enough CPU
         *         that logger_task gets measurably delayed -- this is what
         *         makes the latency measurement in README step 3 an actual
         *         worst-case instead of an idle-system number. Document the
         *         loop size/duration you picked in REPORT.md. */
         for (uint32_t i = 0; i < 375; i++) {
            counter++;
        }vTaskDelay(pdMS_TO_TICKS(3));
    }  
}
