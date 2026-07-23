#include <cstdio>
#include "FreeRTOSConfig.h"
#include <FreeRTOS.h>
#include <task.h>
#include "key.h"
#include "vector_pid_task.h"
#include "key_task.h"

static constexpr const char *NAME  = "key";
static constexpr configSTACK_DEPTH_TYPE STACK = 256;
static constexpr UBaseType_t PRIO = 3;

static float clampf(float v, float lo, float hi)
{
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

static void key_task(void *arg)
{
    (void) arg;
    key k0(B6);
    key k1(B7);
    key k2(B14);
    key k3(B15);

    while (1)
    {
        if (k0.key_tick() == key_event::click)
            set_left_target_rpm(clampf(left_base_rpm + 100.0f, 0.0f, 8000.0f));
        if (k2.key_tick() == key_event::click)
            set_left_target_rpm(clampf(left_base_rpm - 100.0f, 0.0f, 8000.0f));
        if (k1.key_tick() == key_event::click)
            set_right_target_rpm(clampf(right_base_rpm + 100.0f, 0.0f, 8000.0f));
        if (k3.key_tick() == key_event::click)
            set_right_target_rpm(clampf(right_base_rpm - 100.0f, 0.0f, 8000.0f));
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

void key_task_create(void)
{
    if (xTaskCreate(key_task, NAME, STACK, NULL, PRIO, NULL) != pdPASS)
    {
        printf("[err] key task create failed\r\n");
    }
}
