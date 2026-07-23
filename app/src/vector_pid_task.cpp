#include <cstdio>
#include <cmath>
#include "FreeRTOSConfig.h"
#include <FreeRTOS.h>
#include <task.h>
#include "zf_common_headfile.h"
#include "encoder.h"
#include "pid.h"
#include "tracking_task.h"
#include "imu_task.h"
#include "vector_pid_task.h"
#include "debug_print.h"

/* 左边：pwm:PB4 in1:PB0 in2:PB5 EA:PB11 EB:PB10 */
/* 右边：pwm:PB1 in1:PB9 in2:PB8 EA:PB12 EB:PB13 */
/* 循迹：TX: PA14 RX: PA13 */
/* IMU ：PA8=SCL PA9=SDA (I2C) */


// adc 读取转换电压为前馈
static uint16_t adc_read_manual(void)
{
    static bool inited = false;
    if (!inited)
    {
        inited = true;
        adc_init(ADC0_CH7_A22, ADC_12BIT);
    }
    return adc_convert(ADC0_CH7_A22);
}

static constexpr const char *NAME  = "vecpid";
static constexpr configSTACK_DEPTH_TYPE STACK = 1024;
static constexpr UBaseType_t PRIO = 4;
static constexpr float TS = 0.01f;

// adc相关常量
static constexpr float ADC_VREF  = 3.3f;
static constexpr float ADC_FULL  = 4095.0f;
static constexpr float DIV_RATIO = 11.0f;
static constexpr float V_NOMINAL = 12.0f;

//pid相关常量
volatile float left_base_rpm      = 2500.0f;
volatile float right_base_rpm     = 2500.0f;
volatile float left_actual_rpm    = 0.0f;
volatile float right_actual_rpm   = 0.0f;
volatile float left_setpoint_rpm  = 0.0f;
volatile float right_setpoint_rpm = 0.0f;
volatile float left_out_val       = 0.0f;
volatile float right_out_val      = 0.0f;
volatile float vin_actual         = 0.0f;


// pid 实例化
pid left_motor_pid (0.5f, 0.01f, 0.0f, TS, -100.0f, 100.0f);
pid right_motor_pid(0.5f, 0.01f, 0.0f, TS, -100.0f, 100.0f);
pid yaw_pid(0.68f, 0.0f, 0.0f, TS, -1.0f, 1.0f);

// pid和循迹、imu系数
volatile float steer_kp  = 0.12f;
volatile float steer_kd  = 0.001f;
volatile float gz_k      = -0.005f;
volatile float turn_k    = 0.30f;
volatile float target_yaw = 0.0f;
volatile float yaw_gain  = 0.0f;

volatile running_event r_e     = running_event::straight;
volatile uint16_t lap_count    = 0;
volatile uint8_t  corner_count = 0;
volatile uint16_t target_laps  = 2;

static constexpr float PWM_MAX = 10000.0f;

// TB6612电机方向引脚初始化
static void motor_init(void)
{
    gpio_init(B0, GPO, GPIO_LOW, GPO_PUSH_PULL);   gpio_set_level(B0, 0);
    gpio_init(B5, GPO, GPIO_LOW, GPO_PUSH_PULL);   gpio_set_level(B5, 0);
    gpio_init(B9, GPO, GPIO_LOW, GPO_PUSH_PULL);   gpio_set_level(B9, 0);
    gpio_init(B8, GPO, GPIO_LOW, GPO_PUSH_PULL);   gpio_set_level(B8, 0);

    pwm_init(PWM_TIM_A1_CH0_B4, 20000, 0);
    pwm_init(PWM_TIM_A1_CH1_B1, 20000, 0);
}


// 电机设置
static void motor_apply_left(float out)
{
    uint32_t d;
    if (out >= 0.0f) {
        gpio_set_level(B0, 0); gpio_set_level(B5, 1);
        d = (uint32_t)out;
    } else {
        gpio_set_level(B0, 0); gpio_set_level(B5, 0);
        d = 0;
    }
    if (d > 10000) d = 10000;
    pwm_set_duty(PWM_TIM_A1_CH0_B4, d);
}

static void motor_apply_right(float out)
{
    uint32_t d;
    if (out >= 0.0f) {
        gpio_set_level(B9, 0); gpio_set_level(B8, 1);
        d = (uint32_t)out;
    } else {
        gpio_set_level(B9, 0); gpio_set_level(B8, 0);
        d = 0;
    }
    if (d > 10000) d = 10000;
    pwm_set_duty(PWM_TIM_A1_CH1_B1, d);
}

// 小车速度环+电压前馈+循迹+imu融合任务计算
static void vector_pid_task_entry(void *pv)
{
    (void) pv;

    motor_init();

    static motor_encoder left_enc (B10, B11, 13);
    static motor_encoder right_enc(B12, B13, 13);

    {
        uint16_t test = adc_read_manual();
        VECPID_DBG("ADC test raw=%d vin=%.2fV\r\n", (int)test, (double)((float)test / ADC_FULL * ADC_VREF * DIV_RATIO));
        test = adc_read_manual();
        VECPID_DBG("ADC test2 raw=%d\r\n", (int)test);
    }

    left_enc.start();
    right_enc.start();

    left_motor_pid.set_limits(0.0f, PWM_MAX);
    right_motor_pid.set_limits(0.0f, PWM_MAX);

    motor_apply_left(5000.0f);
    motor_apply_right(5000.0f);
    vTaskDelay(pdMS_TO_TICKS(500));

    motor_apply_left(0.0f);
    motor_apply_right(0.0f);
    vTaskDelay(pdMS_TO_TICKS(500));

    left_enc.reset();
    right_enc.reset();
    left_motor_pid.reset();
    right_motor_pid.reset();

    if (isfinite(imu_yaw))
    {
        target_yaw = imu_yaw;
    }

    TickType_t last_wake = xTaskGetTickCount();
    static constexpr TickType_t ticks = pdMS_TO_TICKS(10);
    const float l_cpr = left_enc.lines() * 4.0f;
    const float r_cpr = right_enc.lines() * 4.0f;

    static constexpr int SPD_WIN = 5;
    static constexpr float WIN_S = SPD_WIN * TS;
    int32_t l_hist[SPD_WIN] = {0}, r_hist[SPD_WIN] = {0};
    int spd_idx = 0;
    bool spd_ready = false;
    float l_rpm_f = 0.0f, r_rpm_f = 0.0f;

    static constexpr float TWO_PI  = 2.0f * (float)M_PI;

    while (1)
    {
        vTaskDelayUntil(&last_wake, ticks);

        int32_t l_cnt, r_cnt;
        taskENTER_CRITICAL();
        l_cnt = left_enc.get_count();
        r_cnt = right_enc.get_count();
        taskEXIT_CRITICAL();

        int32_t l_old = l_hist[spd_idx], r_old = r_hist[spd_idx];
        l_hist[spd_idx] = l_cnt; r_hist[spd_idx] = r_cnt;
        if (++spd_idx >= SPD_WIN) { spd_idx = 0; spd_ready = true; }

        float l_rpm = spd_ready ? ((l_cnt - l_old) / WIN_S * 60.0f / l_cpr) : 0.0f;
        float r_rpm = spd_ready ? ((r_cnt - r_old) / WIN_S * 60.0f / r_cpr) : 0.0f;

        constexpr float ALPHA = 0.5f;
        l_rpm_f += ALPHA * (l_rpm - l_rpm_f);
        r_rpm_f += ALPHA * (r_rpm - r_rpm_f);
        left_actual_rpm  = l_rpm_f;
        right_actual_rpm = r_rpm_f;

        static uint32_t last_vin = 0;
        if ((xTaskGetTickCount() - last_vin) >= pdMS_TO_TICKS(500))
        {
            last_vin = xTaskGetTickCount();
            uint16_t raw = adc_read_manual();
            vin_actual = (float) raw / ADC_FULL * ADC_VREF * DIV_RATIO;
        }
        float ff = V_NOMINAL / vin_actual;
        if (vin_actual < 8.0f || vin_actual > 14.0f) ff = 1.0f;
        if (ff > 1.5f) ff = 1.5f;

        {
            static bool  in_corner   = false;
            static int   corner_deb  = 0;
            static int   cooldown    = 0;
            static int32_t enc_dist   = 0;
            static int32_t l_prev     = 0, r_prev = 0;
            static int32_t total_dist  = 0;
            static constexpr float CORNER_IN  = 2.0f;
            static constexpr float CORNER_OUT = 1.0f;
            static constexpr int   DEB_CNT    = 2;
            static constexpr int   COOL_TICKS = 60;

            int32_t delta = (l_cnt > l_prev ? l_cnt - l_prev : l_prev - l_cnt)
                          + (r_cnt > r_prev ? r_cnt - r_prev : r_prev - r_cnt);
            enc_dist  += delta;
            total_dist += delta;
            l_prev = l_cnt;
            r_prev = r_cnt;

            if (cooldown > 0)
                cooldown--;

            float ae = fabsf(err);

            if (!in_corner && ae > CORNER_IN)
            {
                if (++corner_deb >= DEB_CNT && cooldown == 0)
                {
                    in_corner = true;
                    corner_deb = 0;
                }
            }
            else if (!in_corner)
                corner_deb = 0;

            if (in_corner && ae < CORNER_OUT)
            {
                if (++corner_deb >= DEB_CNT)
                {
                    in_corner = false;
                    corner_deb = 0;
                    cooldown = COOL_TICKS;

                    static constexpr int32_t MIN_CORNER_DIST = 300;
                    static bool   first_corner = true;
                    static int32_t avg_lap_dist = 0;
                    static int32_t lap_count_since = 0;

                    if (first_corner || enc_dist > MIN_CORNER_DIST)
                    {
                        first_corner = false;
                        corner_count++;
                        enc_dist = 0;
                    }

                    if (corner_count >= 4 ||
                        (avg_lap_dist > 0 && total_dist > avg_lap_dist * 1.3f))
                    {
                        corner_count = 0;
                        if (lap_count_since == 0)
                        {
                            avg_lap_dist = total_dist;
                        }
                        else
                        {
                            avg_lap_dist = (avg_lap_dist * (int32_t)lap_count_since + total_dist)
                                         / (int32_t)(lap_count_since + 1);
                        }
                        lap_count_since++;
                        total_dist = 0;
                        lap_count++;
                        VECPID_DBG("vecpid: lap %d (avgDist=%ld)\r\n", lap_count, (long)avg_lap_dist);
                    }
                }
            }
            else if (in_corner)
                corner_deb = 0;
        }

        float base_avg = (left_base_rpm + right_base_rpm) * 0.5f;

        float abs_err = fabsf(err);
        float ratio = (abs_err > 0.3f) ? fminf((abs_err - 0.3f) / 1.2f, 1.0f) : 0.0f;

        float turn_blend = 1.0f - (1.0f - turn_k) * ratio;
        float eff_base = base_avg * turn_blend;
        r_e = (abs_err > 0.5f) ? running_event::turning : running_event::straight;

        static uint32_t run_ticks = 0;
        run_ticks++;
        if (run_ticks > 300 && lap_count >= target_laps) eff_base = 0.0f;

        static float prev_err = 0.0f;
        float err_rate = (err - prev_err) / TS;
        prev_err = err;
        float dyn_kp = steer_kp * (1.0f + ratio * 1.0f);
        float track_fix = (dyn_kp * err + steer_kd * err_rate) * base_avg;

        track_fix += gz_k * imu_gz;

        {
            float yaw_err = imu_yaw - target_yaw;
            while (yaw_err >  (float)M_PI) yaw_err -= TWO_PI;
            while (yaw_err < -(float)M_PI) yaw_err += TWO_PI;
            float yaw_out = yaw_pid.calculate(0.0f, yaw_err);
            track_fix += yaw_out * yaw_gain * base_avg;
        }

        if (track_fix >  base_avg) track_fix =  base_avg;
        if (track_fix < -base_avg) track_fix = -base_avg;

        left_setpoint_rpm  = eff_base + track_fix;
        right_setpoint_rpm = eff_base - track_fix;

        float left_out  = left_motor_pid.calculate(left_setpoint_rpm, l_rpm_f) * ff;
        float right_out = right_motor_pid.calculate(right_setpoint_rpm, r_rpm_f) * ff;

        if (left_out  >  PWM_MAX) left_out  =  PWM_MAX;
        if (left_out  <  0.0f)    left_out  =  0.0f;
        if (right_out >  PWM_MAX) right_out =  PWM_MAX;
        if (right_out <  0.0f)    right_out =  0.0f;

        left_out_val  = left_out;
        right_out_val = right_out;

        motor_apply_left(left_out);
        motor_apply_right(right_out);

        static int dbg = 0;
        if (++dbg >= 100)
        {
            dbg = 0;
            VECPID_DBG("L%d C%d yaw=%.2f gz=%.0f err=%.2f vin=%.1f\r\n",
                   lap_count, corner_count, (double)imu_yaw, (double)imu_gz, (double)err, (double)vin_actual);
        }
    }
}

// 暴露接口
void vector_pid_task_create(void)
{
    if (xTaskCreate(vector_pid_task_entry, NAME, STACK, NULL, PRIO, NULL) != pdPASS)
    {
        printf("[err] vecpid task create failed\r\n");
    }
}

// 用于oled和按键调参的接口
void set_left_target_rpm(float rpm)
{
    left_base_rpm  = rpm;
}

void set_right_target_rpm(float rpm)
{
    right_base_rpm = rpm;
}

void set_both_target_rpm(float rpm)
{
    left_base_rpm = right_base_rpm = rpm;
}

float get_left_actual_rpm(void)
{
    return left_actual_rpm;
}

float get_right_actual_rpm(void)
{
    return right_actual_rpm;
}
