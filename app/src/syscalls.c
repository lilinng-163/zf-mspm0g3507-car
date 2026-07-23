#include <sys/stat.h>
#include <sys/types.h>
#include <errno.h>
#include <stdint.h>
#include "ti_msp_dl_config.h"

extern void uart0_putchar(uint8_t c);

int _write(int fd, const void *buf, size_t count)
{
    const uint8_t *p = (const uint8_t *)buf;
    for (size_t i = 0; i < count; i++)
    {
        uart0_putchar(p[i]);
    }
    return (int)count;
}

int _read(int fd, void *buf, size_t count)
{
    (void)fd; (void)buf; (void)count;
    return -1;
}

int _close(int fd)
{
    (void)fd;
    return -1;
}

int _fstat(int fd, struct stat *st)
{
    (void)fd; (void)st;
    return -1;
}

int _lseek(int fd, off_t offset, int whence)
{
    (void)fd; (void)offset; (void)whence;
    return -1;
}

int _isatty(int fd)
{
    (void)fd;
    return 1;
}

void *_sbrk(ptrdiff_t incr)
{
    extern char __heap_start__;
    extern char __heap_end__;
    static char *heap_end = &__heap_start__;
    char *prev_heap_end = heap_end;
    if (heap_end + incr > &__heap_end__)
    {
        errno = ENOMEM;
        return (void *)-1;
    }
    heap_end += incr;
    return (void *)prev_heap_end;
}
