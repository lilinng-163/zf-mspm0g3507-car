/* Stubs for excluded zf_common_debug.c */

#include "zf_common_headfile.h"
#include "FreeRTOS.h"
#include "task.h"

volatile uint8 zf_debug_init_flag = 0;

void debug_assert_handler(uint8 pass, char *file, int line)
{
    (void)file; (void)line;
    if (!pass) { taskDISABLE_INTERRUPTS(); for (;;) {} }
}

void debug_log_handler(uint8 pass, char *str, char *file, int line)
{
    (void)pass; (void)str; (void)file; (void)line;
}

void debug_output_struct_init(debug_output_struct *info) { (void)info; }
void debug_output_init(debug_output_struct *info) { (void)info; }
void debug_assert_enable(void) {}
void debug_assert_disable(void) {}

uint32 debug_send_buffer(const uint8 *buff, uint32 len)
{
    for (uint32 i = 0; i < len; i++)
        uart_write_byte(UART_0, buff[i]);
    return len;
}

uint32 debug_read_ring_buffer(uint8 *buff, uint32 len) { (void)buff; (void)len; return 0; }
void debug_interrupr_handler(void) {}
