#include <stdint.h>
#include <stdio.h>

#include "FreeRTOSConfig.h"
#include <FreeRTOS.h>
#include <task.h>

#include "zf_common_headfile.h"
#include "uart.h"
#include "led_task.h"
#include "oled_task.h"
#include "key_task.h"
#include "vector_pid_task.h"
#include "servo_task.h"
#include "imu_task.h"
#include "tracking_task.h"

int main(void)
{
    clock_init(SYSTEM_CLOCK_80M);

    uart0_init();

    printf("MSPM0G3507 80MHz UART0 OK\r\n");
    printf(" __        __   _  ____  \r\n"
           " \\ \\      / /__| |/ ___|___  _ __ ___   ___\r\n"
           "  \\ \\ /\\ / / _ \\ | |   / _ \\| '_ ` _ \\ / _ \\\r\n"
           "   \\ V  V /  __/ | |__| (_) | | | | | |  __/\r\n"
           "    \\_/\\_/ \\___|_|\\____\\___/|_| |_| |_|\\___|\r\n\n");

    led_task_create();
    oled_task_create();
    key_task_create();
    servo_task_create();
    imu_task_create();
    tracking_task_create();
    vector_pid_task_create();

    vTaskStartScheduler();
    return (0);
}

void vApplicationMallocFailedHook(void)
{
    taskDISABLE_INTERRUPTS();
    for (;;) { }
}

void vApplicationIdleHook(void) { }

void vApplicationStackOverflowHook(TaskHandle_t pxTask, char *pcTaskName)
{
    (void)pcTaskName;
    (void)pxTask;
    taskDISABLE_INTERRUPTS();
    for (;;) { }
}

#if (configSUPPORT_STATIC_ALLOCATION == 1)
void vApplicationGetIdleTaskMemory(StaticTask_t **ppxIdleTaskTCBBuffer,
    StackType_t **ppxIdleTaskStackBuffer, configSTACK_DEPTH_TYPE *pulIdleTaskStackSize)
{
    static StaticTask_t xIdleTaskTCB;
    static StackType_t uxIdleTaskStack[configMINIMAL_STACK_SIZE];
    *ppxIdleTaskTCBBuffer = &xIdleTaskTCB;
    *ppxIdleTaskStackBuffer = uxIdleTaskStack;
    *pulIdleTaskStackSize = configMINIMAL_STACK_SIZE;
}

void vApplicationGetTimerTaskMemory(StaticTask_t **ppxTimerTaskTCBBuffer,
    StackType_t **ppxTimerTaskStackBuffer, configSTACK_DEPTH_TYPE *pulTimerTaskStackSize)
{
    static StaticTask_t xTimerTaskTCB;
    static StackType_t uxTimerTaskStack[configTIMER_TASK_STACK_DEPTH];
    *ppxTimerTaskTCBBuffer = &xTimerTaskTCB;
    *ppxTimerTaskStackBuffer = uxTimerTaskStack;
    *pulTimerTaskStackSize = configTIMER_TASK_STACK_DEPTH;
}
#endif
