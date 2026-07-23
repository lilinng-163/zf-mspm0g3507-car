#pragma once
#include "zf_common_headfile.h"

class led
{
public:
    led(gpio_pin_enum pin);
    void on(void);
    void off(void);
    void toggle(void);
    void set(bool on);
    bool get_status(void);
private:
    gpio_pin_enum pin;
    bool status;
};
