#include <cstdio>
#include "uart.h"

uart::uart(uart_index_enum _index) : index(_index) {}

void uart::write_byte(uint8_t b)
{
    uart_write_byte(index, b);
}

void uart::write(const char *buf, int len)
{
    for (int i = 0; i < len; i++)
        uart_write_byte(index, (uint8_t)buf[i]);
}

void uart::print(const char *s)
{
    while (*s) uart_write_byte(index, (uint8_t)*s++);
}

extern "C" void uart0_init(void)
{
    uart_init(UART_0, 115200, UART0_TX_A10, UART0_RX_A11);
    DL_UART_Main_setBaudRateDivisor(UART0, 86, 52);
    setvbuf(stdout, NULL, _IONBF, 0);
}

extern "C" void uart0_putchar(uint8_t c)
{
    uart_write_byte(UART_0, c);
}
