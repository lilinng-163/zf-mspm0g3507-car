#pragma once
#include "zf_common_headfile.h"

enum class key_status : uint8_t {
    idle, debounce, pressed, long_pressed, release
};
enum class key_event : uint8_t {
    none, click, long_press, repeat, doubleclick
};

class key {
public:
    key(gpio_pin_enum pin);
    key_event key_tick(void);
private:
    gpio_pin_enum pin;
    key_status s = key_status::idle;
    uint32_t m_enter_tick = 0;
    static constexpr uint32_t debounce_ms = 30;
    static constexpr uint32_t long_pressed_ms = 800;
    bool is_pressed(void);
};
