#include "tracking.h"

int tracking::feed_byte(uint8_t byte)
{
    if (rx_len >= BUF_SIZE)
        rx_len = 0;

    rx_buf[rx_len++] = byte;

    if (byte != TAIL)
        return -1;

    if (rx_len == 0 || rx_buf[0] != HEAD)
    {
        sync_to_header();
        if (rx_len == 0 || rx_buf[0] != HEAD)
        {
            rx_len = 0;
            return -1;
        }
    }

    parse_frame();
    rx_len = 0;
    return 0;
}

void tracking::sync_to_header(void)
{
    for (size_t i = 0; i < rx_len; i++)
    {
        if (rx_buf[i] == HEAD)
        {
            size_t j = 0;
            for (size_t k = i; k < rx_len; k++)
            {
                rx_buf[j++] = rx_buf[k];
            }
            rx_len = j;
            return;
        }
    }
    rx_len = 0;
}

void tracking::parse_frame(void)
{
    if (rx_len < 4)
        return;

    if (rx_buf[0] != HEAD)
        return;

    char mode = static_cast<char>(rx_buf[1]);
    if (mode != 'A' && mode != 'D')
        return;

    if (rx_buf[2] != ',')
        return;

    size_t pos = 3;

    if (mode == 'D')
    {
        for (int ch = 0; ch < 8; ch++)
        {
            while (pos < rx_len && rx_buf[pos] != ':')
                pos++;
            pos++;
            digital_values[ch] = (pos < rx_len && rx_buf[pos] == '1') ? 1 : 0;
            while (pos < rx_len && rx_buf[pos] != ',' && rx_buf[pos] != TAIL)
                pos++;
            pos++;
        }
        digital = true;
    }
    else
    {
        for (int ch = 0; ch < 8; ch++)
        {
            while (pos < rx_len && rx_buf[pos] != ':')
                pos++;
            pos++;
            uint16_t val = 0;
            while (pos < rx_len && rx_buf[pos] != ',' && rx_buf[pos] != TAIL)
            {
                if (rx_buf[pos] >= '0' && rx_buf[pos] <= '9')
                    val = val * 10 + static_cast<uint16_t>(rx_buf[pos] - '0');
                pos++;
            }
            analog_values[ch] = val;
            pos++;
        }
        digital = false;
    }
}
