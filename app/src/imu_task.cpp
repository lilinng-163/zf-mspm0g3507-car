#include <cstdio>
#include <cstring>
#include <cmath>
#include "FreeRTOSConfig.h"
#include <FreeRTOS.h>
#include <task.h>

#include "zf_common_headfile.h"
#include "zf_driver_soft_iic.h"
#include "imu_task.h"
#include "debug_print.h"

// imu(亚博九轴)：i2c协议

static constexpr const char *NAME  = "imu";
static constexpr configSTACK_DEPTH_TYPE STACK = 512;
static constexpr UBaseType_t PRIO = 3;

volatile float imu_yaw = 0.0f;
volatile float imu_gz  = 0.0f;

static constexpr uint8_t IMU_I2C_ADDR = 0x23;

static float le32f(const unsigned char *p)
{
    int32_t bits = static_cast<int32_t>(p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24));
    float f;
    std::memcpy(&f, &bits, sizeof(f));
    return f;
}

static void imu_task(void *pv)
{
    (void) pv;
    IMU_DBG("imu_task start\r\n");

    soft_iic_info_struct iic;
    soft_iic_init(&iic, IMU_I2C_ADDR, 20, A8, A9);

    unsigned char buf[18];
    uint32_t print_cnt = 0;

    while (1)
    {
        vTaskDelay(pdMS_TO_TICKS(10));

        soft_iic_read_8bit_registers(&iic, 0x04, buf, 18);

        int16_t gz = (int16_t)((buf[11] << 8) | buf[10]);
        imu_gz = (float)gz;

        soft_iic_read_8bit_registers(&iic, 0x26, buf, 12);

        float roll  = le32f(buf + 0);
        float pitch = le32f(buf + 4);
        float yaw   = le32f(buf + 8);
        if (isfinite(yaw)) { imu_yaw = yaw; }

        print_cnt++;
        if (print_cnt >= 20)
        {
            print_cnt = 0;
            if (isfinite(roll) && isfinite(pitch) && isfinite(yaw))
            {
                float roll_deg  = roll  * 180.0f / 3.14159265f;
                float pitch_deg = pitch * 180.0f / 3.14159265f;
                float yaw_deg   = yaw   * 180.0f / 3.14159265f;
                IMU_DBG("R:%.1f P:%.1f Y:%.1f Gz:%d\r\n",
                        roll_deg, pitch_deg, yaw_deg, (int)imu_gz);
            }
        }
    }
}

void imu_task_create(void)
{
    if (xTaskCreate(imu_task, NAME, STACK, NULL, PRIO, NULL) != pdPASS)
    {
        printf("[err] imu task create failed\r\n");
    }
}
