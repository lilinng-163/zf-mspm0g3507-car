#pragma once
#include "zf_common_headfile.h"

#ifdef __cplusplus
class uart {
public:
    uart(uart_index_enum _index);
    void write_byte(uint8_t b);
    void write(const char *buf, int len);
    void print(const char *s);
private:
    uart_index_enum index;
};

extern "C" {
#endif
void uart0_init(void);
void uart0_putchar(uint8_t c);
#ifdef __cplusplus
}
#endif
