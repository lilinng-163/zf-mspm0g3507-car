#pragma once
#include <cstdint>
#include "zf_common_headfile.h"
#include "zf_driver_soft_iic.h"

class oled096 {
public:
    oled096(gpio_pin_enum scl, gpio_pin_enum sda);
    int set_pixel(uint16_t x, uint16_t y);
    int clear_pixel(uint16_t x, uint16_t y);
    int clear(void);
    int refresh(void);
    int show_string(const char *str, uint16_t x, uint16_t y);
    int show_num(int num, uint16_t x, uint16_t y);
private:
    soft_iic_info_struct iic;
    unsigned char buffer[1024];
    int write_cmd(unsigned char cmd);
    int write_data(unsigned char data);
    int setcursor(unsigned char x, unsigned char y);
};
