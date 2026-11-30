/* Week 4 / Ex2 -- batches samples from sample_queue and writes them to
 * UART in blocks of LOG_BLOCK_SAMPLES.
 * Native FreeRTOS API only.
 */
#include <string.h>

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

#include "main.h"
#include "params.h"
#include "datalogger_types.h"
#include "sampler_isr.h"
#include "logger_task.h"
#include "process_task.h"

static sensor_sample_t block[LOG_BLOCK_SAMPLES];
static TaskHandle_t    logger_handle;
volatile uint32_t tx_err; 
volatile uint32_t queue_out_hwm;
extern UART_HandleTypeDef huart1;

volatile uint32_t tx_cycles_max;          
volatile uint32_t tx_t_start;
void logger_task(void *argument)
{
    (void)argument;
    uint32_t filled = 0;
    logger_handle = xTaskGetCurrentTaskHandle();
    for (;;) {
        /* TODO 1: xQueueReceive(sample_queue, &block[filled], portMAX_DELAY).
         *
         * TODO 2: once filled == LOG_BLOCK_SAMPLES, HAL_UART_Transmit (or
         *         _DMA) the whole block out over USART1 at UART_BAUD, then
         *         reset filled = 0. Pick a wire format (binary struct dump
         *         or text) and document it in REPORT.md so your own
         *         decoding script in ex3 can parse it.
         *
         * TODO 3: if you need to know whether the queue is backing up
         *         (ex1 REPORT.md section 5), check uxQueueMessagesWaiting()
         *         here and report the high-water mark in week4/ex3. */
         
        xQueueReceive(queue_out, &block[filled], portMAX_DELAY);
        filled++;
        uint32_t depth = uxQueueMessagesWaiting(queue_out) + 1U;
        if (depth > queue_out_hwm) {
            queue_out_hwm = depth;
        }
        if (filled == LOG_BLOCK_SAMPLES) {
            filled = 0; 
            (void)ulTaskNotifyTake(pdTRUE, 0);
            tx_t_start = DWT->CYCCNT;
            if (HAL_UART_Transmit_IT(&huart1, (uint8_t *)block, sizeof(block)) == HAL_OK) {
                if (ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(100)) == 0) {
                    tx_err++;
                }
            }else {
                tx_err++;
            }
        }
    }
}
