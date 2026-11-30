/* Week 4 / Ex2 -- data logger mini project, main implementation.
 * Native FreeRTOS API only.
 */
#include "FreeRTOS.h"
#include "task.h"

#include "main.h"
#include "params.h"
#include "mpu6050.h"
#include "sampler_isr.h"
#include "logger_task.h"
#include "process_task.h"
#include "measure_task.h"

extern TIM_HandleTypeDef htim2;
extern UART_HandleTypeDef huart1;
TaskHandle_t logger_handle = NULL;
TaskHandle_t sensor_task_handle = NULL;
TaskHandle_t process_task_handle = NULL;
void app_main(void)
{
    mpu6050_init();
    sampler_isr_init();
    process_task_init();
    /* TODO: xTaskCreate(logger_task, ...) at the priority you justified in
     *       week4/ex1/REPORT.md section 1. Do not pick priorities
     *       differently here without updating the design doc. */

       BaseType_t ok = xTaskCreate(
        logger_task,
        "logger_task",
        256,
        NULL,
        1,
        &logger_handle
    );

    configASSERT(ok == pdPASS);
    BaseType_t ko = xTaskCreate(
        measure_task,
        "measure_task",
        256,
        NULL,
        1,
        NULL
        );
    configASSERT(ko == pdPASS);
    BaseType_t hi = xTaskCreate(
        noise_task,
        "noise_task",
        128,
        NULL,
        3,
        NULL
    );

    configASSERT(hi == pdPASS);
    HAL_TIM_Base_Start_IT(&htim2);
    DWT->CYCCNT = 0;
    vTaskStartScheduler();

    for (;;) {
    }
}
