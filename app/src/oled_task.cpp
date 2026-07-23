#include "oled_task.h"
#include "oled.h"
#include "vector_pid_task.h"
#include <cstdio>
#include "FreeRTOSConfig.h"
#include <FreeRTOS.h>
#include <task.h>

// oled任务，显示参数和按键配合调参

static void oled_task(void *arg)
{
    (void) arg;
    static oled096 screen(B2, B3);
    char buf[32];
    while (1) {
        vTaskDelay(pdMS_TO_TICKS(15));
        snprintf(buf, 32, "SP L%-5d R%-5d", (int) left_base_rpm, (int) right_base_rpm);
        screen.show_string(buf, 0, 0);
        snprintf(buf, 32, "AC L%-5d R%-5d", (int) left_actual_rpm, (int) right_actual_rpm);
        screen.show_string(buf, 0, 16);
        snprintf(buf, 32, "OT L%-5d R%-5d", (int) left_out_val, (int) right_out_val);
        screen.show_string(buf, 0, 32);
        snprintf(buf, 32, "V%d.%dV  LAP%d   ", (int) vin_actual, (int)(vin_actual * 10.0f) % 10, (int) lap_count);
        screen.show_string(buf, 0, 48);
        screen.refresh();
    }
}

void oled_task_create(void)
{
    if (xTaskCreate(oled_task, "oled", 768, NULL, 2, NULL) != pdPASS)
    {
        printf("[err] oled task create failed\r\n");
    }
}
