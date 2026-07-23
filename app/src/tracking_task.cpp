#include <cstdio>
#include <cstdint>
#include "FreeRTOSConfig.h"
#include <FreeRTOS.h>
#include <task.h>
#include <queue.h>

#include "uart.h"
#include "tracking.h"
#include "tracking_task.h"
#include "debug_print.h"

static constexpr char digital_cmd[] = "$0,0,1#";

static constexpr const char *NAME  = "tracking";
static constexpr configSTACK_DEPTH_TYPE STACK = 384;
static constexpr UBaseType_t PRIO = 3;
static constexpr UBaseType_t QUEUE_LEN = 256;

static QueueHandle_t track_queue = NULL;

tracking track;
volatile float pos = 0.0f;
volatile float err = 0.0f;

// 中断通知
extern "C" void UART3_IRQHandler(void)
{
    uint8_t b;
    uart_query_byte(UART_3, &b);

    BaseType_t woken = pdFALSE;
    if (track_queue != NULL)
        xQueueSendFromISR(track_queue, &b, &woken);
    portYIELD_FROM_ISR(woken);
}

// 循迹err计算
static void process_frame(void)
{
    float sum = 0, weighted = 0;
    for (int i = 0; i < 8; i++)
    {
        float v = 1.0f - track.digital_values[i];
        sum += v;
        weighted += v * i;
    }
    if (sum < 0.01f) { track.e = tracking::tracking_event::LOST; }
    else if (sum > 7.5f) { track.e = tracking::tracking_event::LOST; }
    else
    {
        pos = weighted / sum;
        err = pos - middle;
        if (err > 0.5f) track.e = tracking::tracking_event::RIGHT;
        else if (err < -0.5f) track.e = tracking::tracking_event::LEFT;
        else track.e = tracking::tracking_event::MIDDLE;
    }

    static uint32_t cnt = 0;
    if (++cnt >= 5)
    {
        cnt = 0;
        const char *evt = "LOST";
        if (track.e == tracking::tracking_event::MIDDLE) evt = "MID";
        else if (track.e == tracking::tracking_event::LEFT)  evt = "LEFT";
        else if (track.e == tracking::tracking_event::RIGHT) evt = "RIGHT";
        TRACKING_DBG("D: %d,%d,%d,%d,%d,%d,%d,%d pos=%.2f err=%.2f %s\r\n",
                     track.digital_values[0], track.digital_values[1],
                     track.digital_values[2], track.digital_values[3],
                     track.digital_values[4], track.digital_values[5],
                     track.digital_values[6], track.digital_values[7],
                     (double)pos, (double)err, evt);
    }
}

// 
static void tracking_task(void *pv)
{
    (void) pv;
    TRACKING_DBG("tracking_task start\r\n");

    uart_init(UART_3, 115200, UART3_TX_A14, UART3_RX_A13);
    uart_set_interrupt_config(UART_3, UART_INTERRUPT_CONFIG_RX_ENABLE);
    static uart track_uart(UART_3);

    track_uart.write(digital_cmd, sizeof(digital_cmd) - 1);

    while (1)
    {
        uint8_t byte;
        if (xQueueReceive(track_queue, &byte, portMAX_DELAY) == pdTRUE)
        {
            if (track.feed_byte(byte) == 0) process_frame();
        }
    }
}

void tracking_task_create(void)
{
    track_queue = xQueueCreate(QUEUE_LEN, sizeof(uint8_t));
    if (track_queue == NULL ||
        xTaskCreate(tracking_task, NAME, STACK, NULL, PRIO, NULL) != pdPASS)
    {
        printf("[err] tracking task create failed\r\n");
    }
}
