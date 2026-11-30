#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

#include "main.h"
#include "params.h"
#include "process_task.h"
#include "datalogger_types.h"
#include "sampler_isr.h"
#define FILTER_WINDOW           4U   
#define CYCLES_PER_US   (SystemCoreClock / 1000000UL)
QueueHandle_t queue_out;

volatile uint32_t drop_proc = 0U;        
volatile uint32_t t1_to_t2 = 0U;  /* t1 -> t2: xử lý 1 mẫu */
volatile uint32_t e2e_cycles_max  = 0U;  /* t0 -> t2: từ lúc mẫu nằm trong RAM */
volatile uint32_t deadline_miss   = 0U;  /* số mẫu có t2 - t0 > deadline */

void process_task_init(void)
{
    queue_out = xQueueCreate(16, sizeof(sensor_sample_t));
    configASSERT(queue_out != NULL);

    BaseType_t ok = xTaskCreate(process_task, "process", 128,
                                NULL, 2, NULL);
    configASSERT(ok == pdPASS);
}

void process_task(void *argument)
{
    (void)argument;
    static int16_t buf[6][FILTER_WINDOW] = {{0}};
    int32_t  sum[6] = {0};
    uint32_t idx = 0U;
    uint32_t count = 0U;

    for (;;)
    {
        sensor_sample_t in;
        if (xQueueReceive(queue_raw, &in, portMAX_DELAY) != pdPASS)
        {
            continue;
        }
        GPIOB->BSRR = GPIO_PIN_13;
        uint32_t t1 = DWT->CYCCNT;       

        const int16_t raw[6] = { in.accel_x, in.accel_y, in.accel_z,
                                      in.gyro_x,  in.gyro_y,  in.gyro_z };
        for (uint32_t c = 0U; c < 6; c++)
        {
            sum[c] += (int32_t)raw[c] - (int32_t)buf[c][idx];
            buf[c][idx] = raw[c];
        }
        idx++;
        if (idx >= FILTER_WINDOW)
        {
            idx = 0U;
        }
        if (count < FILTER_WINDOW)
        {
            count++;
        }
        if (count < FILTER_WINDOW)
        {
            continue;                                      
        }

        sensor_sample_t out;
        out.timestamp = in.timestamp;           
        out.accel_x = (int16_t)(sum[0] / (int32_t)FILTER_WINDOW);
        out.accel_y = (int16_t)(sum[1] / (int32_t)FILTER_WINDOW);
        out.accel_z = (int16_t)(sum[2] / (int32_t)FILTER_WINDOW);
        out.gyro_x  = (int16_t)(sum[3] / (int32_t)FILTER_WINDOW);
        out.gyro_y  = (int16_t)(sum[4] / (int32_t)FILTER_WINDOW);
        out.gyro_z  = (int16_t)(sum[5] / (int32_t)FILTER_WINDOW);

        if (xQueueSend(queue_out, &out, 0) != pdPASS)         
        {
            drop_proc++;
        }
        uint32_t t2 = DWT->CYCCNT;                        

        uint32_t proc = t2 - t1;                           
        uint32_t e2e  = t2 - in.timestamp;
        if (proc > t1_to_t2) { t1_to_t2 = proc; }
        if (e2e  > e2e_cycles_max)  { e2e_cycles_max  = e2e;  }
        if (e2e > (uint32_t)ISR_TO_PROC_DEADLINE_US * CYCLES_PER_US)
        {
            deadline_miss++;
        }GPIOB->BRR = GPIO_PIN_13;
    }
}