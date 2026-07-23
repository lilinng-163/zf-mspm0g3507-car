#include <cstdint>
#include <FreeRTOS.h>
#include <task.h>
#include "key.h"

key::key(gpio_pin_enum pin) : pin(pin)
{
    gpio_init(pin, GPI, GPIO_HIGH, GPI_PULL_UP);
}

bool key::is_pressed(void)
{
    return gpio_get_level(pin) == GPIO_LOW;
}

key_event key::key_tick(void)
{
    uint32_t now_tick = xTaskGetTickCount() * portTICK_PERIOD_MS;
    switch(s)
    {
    case key_status::idle:
        if (is_pressed()) { s = key_status::debounce; m_enter_tick = now_tick; }
        return key_event::none;
    case key_status::debounce:
        if (is_pressed()) {
            if ((now_tick - m_enter_tick) > debounce_ms) s = key_status::pressed;
        } else {
            s = key_status::idle;
        }
        return key_event::none;
    case key_status::pressed:
        if (!is_pressed()) {
            s = key_status::release;
            return key_event::click;
        } else {
            if ((now_tick - m_enter_tick) > long_pressed_ms) {
                s = key_status::long_pressed;
                return key_event::long_press;
            }
        }
        break;
    case key_status::long_pressed:
        if (!is_pressed()) s = key_status::release;
        else return key_event::long_press;
        break;
    case key_status::release:
        if (!is_pressed()) s = key_status::idle;
        break;
    }
    return key_event::none;
}
