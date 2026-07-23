#include <cstdint>
#include "FreeRTOSConfig.h"
#include <FreeRTOS.h>
#include <task.h>
#include "encoder.h"

static motor_encoder *s_encoders[8];
static int s_encoder_count = 0;

motor_encoder::motor_encoder(gpio_pin_enum _pin_a, gpio_pin_enum _pin_b,
                             int32_t _lines, bool _invert)
    : pin_a(_pin_a), pin_b(_pin_b), enc_lines(_lines), m_invert(_invert)
{
    gpio_init(pin_a, GPI, GPIO_HIGH, GPI_PULL_UP);
    gpio_init(pin_b, GPI, GPIO_HIGH, GPI_PULL_UP);

    uint8_t a_idx = pin_a & 0x1F;
    uint8_t b_idx = pin_b & 0x1F;
    uint8_t a_grp = (pin_a >> 5) & 0x07;
    uint8_t b_grp = (pin_b >> 5) & 0x07;

    uint32_t reg_val;

    if (a_idx < 16) {
        reg_val = gpio_group[a_grp]->POLARITY15_0;
        reg_val &= ~(0x3U << (a_idx * 2));
        reg_val |=  (0x3U << (a_idx * 2));
        gpio_group[a_grp]->POLARITY15_0 = reg_val;
    } else {
        reg_val = gpio_group[a_grp]->POLARITY31_16;
        reg_val &= ~(0x3U << ((a_idx - 16) * 2));
        reg_val |=  (0x3U << ((a_idx - 16) * 2));
        gpio_group[a_grp]->POLARITY31_16 = reg_val;
    }

    if (b_idx < 16) {
        reg_val = gpio_group[b_grp]->POLARITY15_0;
        reg_val &= ~(0x3U << (b_idx * 2));
        reg_val |=  (0x3U << (b_idx * 2));
        gpio_group[b_grp]->POLARITY15_0 = reg_val;
    } else {
        reg_val = gpio_group[b_grp]->POLARITY31_16;
        reg_val &= ~(0x3U << ((b_idx - 16) * 2));
        reg_val |=  (0x3U << ((b_idx - 16) * 2));
        gpio_group[b_grp]->POLARITY31_16 = reg_val;
    }

    gpio_group[a_grp]->CPU_INT.ICLR  |= (1U << a_idx);
    gpio_group[b_grp]->CPU_INT.ICLR  |= (1U << b_idx);
    gpio_group[a_grp]->CPU_INT.IMASK |= (1U << a_idx);
    gpio_group[b_grp]->CPU_INT.IMASK |= (1U << b_idx);

    if (s_encoder_count < (int)(sizeof(s_encoders) / sizeof(s_encoders[0])))
    {
        s_encoders[s_encoder_count++] = this;
    }

    NVIC_EnableIRQ(GPIOA_INT_IRQn);
    NVIC_EnableIRQ(GPIOB_INT_IRQn);
}

void motor_encoder::start(void)
{
    m_count = 0;
    m_last_a = gpio_get_level(pin_a) ? 1 : 0;
    m_last_b = gpio_get_level(pin_b) ? 1 : 0;
    m_last_count = 0;
    m_last_tick = xTaskGetTickCount() * portTICK_PERIOD_MS;
    m_enabled = true;
}

void motor_encoder::stop(void)
{
    m_enabled = false;
}

int32_t motor_encoder::get_count(void)
{
    return m_count;
}

void motor_encoder::reset(void)
{
    m_count = 0;
    m_last_count = 0;
}

void motor_encoder::on_interrupt(void)
{
    if (!m_enabled) return;

    uint8_t a = gpio_get_level(pin_a) ? 1 : 0;
    uint8_t b = gpio_get_level(pin_b) ? 1 : 0;

    int32_t step = 0;
    if (a != m_last_a) step += (a == b) ? 1 : -1;
    if (b != m_last_b) step += (a == b) ? -1 : 1;

    m_count += m_invert ? -step : step;
    m_last_a = a;
    m_last_b = b;
}

float motor_encoder::get_speed(void)
{
    uint32_t now = xTaskGetTickCount() * portTICK_PERIOD_MS;
    int32_t cnt = get_count();
    uint32_t dt = now - m_last_tick;
    if (dt == 0) return 0.0f;

    float speed = static_cast<float>(cnt - m_last_count) / dt;
    m_last_count = cnt;
    m_last_tick = now;
    return speed;
}

float motor_encoder::get_rpm(void)
{
    if (enc_lines == 0) return 0.0f;
    return get_speed() * 60000.0f / static_cast<float>(enc_lines * 4);
}

void motor_encoder::set_wheel_circumference_mm(float _circumference_mm)
{
    m_circumference_mm = _circumference_mm;
}

float motor_encoder::get_cm_s(void)
{
    if (enc_lines == 0 || m_circumference_mm == 0.0f) return 0.0f;
    float speed = get_speed();
    return speed * 1000.0f / static_cast<float>(enc_lines * 4) * m_circumference_mm / 10.0f;
}

static void dispatch_gpio_interrupts(GPIO_Regs *gpio)
{
    uint32_t mis = gpio->CPU_INT.MIS;
    if (mis == 0) return;

    gpio->CPU_INT.ICLR = mis;

    for (int i = 0; i < s_encoder_count; i++)
    {
        s_encoders[i]->on_interrupt();
    }
}

extern "C" void GROUP1_IRQHandler(void)
{
    uint32_t iidx = DL_Interrupt_getPendingGroup(DL_INTERRUPT_GROUP_1);

    if (iidx & DL_INTERRUPT_GROUP1_IIDX_GPIOA) dispatch_gpio_interrupts(GPIOA);
    if (iidx & DL_INTERRUPT_GROUP1_IIDX_GPIOB) dispatch_gpio_interrupts(GPIOB);
}
