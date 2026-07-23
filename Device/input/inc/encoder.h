#pragma once

#include <cstdint>
#include "zf_common_headfile.h"

class encoder
{
public:
    virtual ~encoder() = default;
    virtual int32_t get_count() = 0;
    virtual void reset() = 0;
    virtual void start() = 0;
    virtual void stop() = 0;
};

class motor_encoder : public encoder
{
public:
    motor_encoder(gpio_pin_enum _pin_a, gpio_pin_enum _pin_b,
                  int32_t _lines, bool _invert = false);

    void start(void) override;
    void stop(void) override;
    int32_t get_count(void) override;
    void reset(void) override;
    int32_t lines(void) const { return enc_lines; }

    void on_interrupt(void);

    float get_speed(void);
    float get_rpm(void);
    float get_cm_s(void);
    void set_wheel_circumference_mm(float _circumference_mm);

    gpio_pin_enum pin_a;
    gpio_pin_enum pin_b;

private:
    int32_t enc_lines;
    bool m_invert = false;
    float m_circumference_mm = 0.0f;

    volatile int32_t m_count = 0;
    volatile uint8_t m_last_a = 0;
    volatile uint8_t m_last_b = 0;
    bool m_enabled = false;

    int32_t m_last_count = 0;
    uint32_t m_last_tick = 0;
};
