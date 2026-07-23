#include "led.h"

led::led(gpio_pin_enum pin) : pin(pin), status(false)
{
    gpio_init(pin, GPO, GPIO_HIGH, GPO_PUSH_PULL);
}

void led::on(void)
{
    gpio_low(pin);
    status = true;
}

void led::off(void)
{
    gpio_high(pin);
    status = false;
}

void led::toggle(void)
{
    gpio_toggle_level(pin);
    status = !status;
}

void led::set(bool on)
{
    if (on) { this->on(); }
    else    { this->off(); }
}

bool led::get_status(void)
{
    return status;
}
