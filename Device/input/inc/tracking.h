#pragma once

#include <cstddef>
#include <cstdint>

class tracking
{
public:
    int feed_byte(uint8_t byte);

    uint8_t digital_values[8] = {0};
    uint16_t analog_values[8] = {0};
    bool digital = true;

    enum class tracking_event : uint8_t
    {
        MIDDLE,
        LEFT,
        RIGHT,
        LOST,
    };
    tracking_event e = tracking_event::LOST;

private:
    void parse_frame(void);
    void sync_to_header(void);

    static constexpr uint8_t HEAD = '$';
    static constexpr uint8_t TAIL = '#';
    static constexpr size_t BUF_SIZE = 128;

    uint8_t rx_buf[BUF_SIZE] = {0};
    size_t rx_len = 0;
};
