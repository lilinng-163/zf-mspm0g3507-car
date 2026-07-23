#include "servo_task.h"
#include <cstdio>
#include <FreeRTOS.h>
#include <task.h>
#include "zf_common_headfile.h"

// 舵机云台(已弃用)

static constexpr configSTACK_DEPTH_TYPE SERVO_TASK_STACK_SIZE = 256;
static constexpr UBaseType_t            SERVO_TASK_PRIORITY   = 2;

static constexpr float SERVO_PERIOD_US = 20000.0f;
static constexpr float PWM_MAX = 10000.0f;

static void servo_set_angle(pwm_channel_enum pin, float angle)
{
    const float min_pulse = 500.0f;
    const float max_pulse = 2500.0f;

    if (angle < 0.0f)   angle = 0.0f;
    if (angle > 180.0f) angle = 180.0f;

    float pulse_us = min_pulse + (max_pulse - min_pulse) * angle / 180.0f;
    float duty = pulse_us / SERVO_PERIOD_US * PWM_MAX;
    if (duty < 0.0f)   duty = 0.0f;
    if (duty > PWM_MAX) duty = PWM_MAX;

    pwm_set_duty(pin, (uint32_t)duty);
}

static void servo_task(void *arg)
{
    (void) arg;

    pwm_init(PWM_TIM_G7_CH0_A28, 50, 0);
    pwm_init(PWM_TIM_G7_CH1_A31, 50, 0);

    vTaskDelay(pdMS_TO_TICKS(25));

    while (1)
    {
        servo_set_angle(PWM_TIM_G7_CH0_A28, 50.0f);
        servo_set_angle(PWM_TIM_G7_CH1_A31, 50.0f);

        vTaskDelay(pdMS_TO_TICKS(20));
    }
}

void servo_task_create(void)
{
    if (xTaskCreate(servo_task, "servo", SERVO_TASK_STACK_SIZE, NULL, SERVO_TASK_PRIORITY, NULL) != pdPASS)
    {
        printf("[err] servo task create failed\r\n");
    }
}
