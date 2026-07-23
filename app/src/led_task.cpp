#include "led_task.h"
#include "led.h"
#include "debug_print.h"

#include <cstdio>
#include "FreeRTOSConfig.h"
#include <FreeRTOS.h>
#include <task.h>

// led任务保活

static constexpr const char *NAME  = "led";
static constexpr configSTACK_DEPTH_TYPE STACK = configMINIMAL_STACK_SIZE;
static constexpr UBaseType_t PRIO = 1;

static void led_task(void *arg)
{
    (void) arg;
    LED_DBG("led start\r\n");

    led led0(A0);

    while (1)
    {
        led0.toggle();
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void led_task_create(void)
{
    if (xTaskCreate(led_task, NAME, STACK, NULL, PRIO, NULL) != pdPASS)
    {
        printf("[err] led task create failed\r\n");
    }
}
