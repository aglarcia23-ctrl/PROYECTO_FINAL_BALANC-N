#pragma once
#include <cstdint>
#include "driver/ledc.h"
#include "driver/gpio.h"

namespace App
{
    struct MotorConfig
    {
        int gpio_num;
        ledc_mode_t mode;
        ledc_channel_t channel;
        ledc_timer_t timer;        
        ledc_timer_bit_t resolution;
        uint32_t freq_hz;
        uint16_t min_us;
        uint16_t max_us;
        const char *name;
    };

    struct DualMotorConfig
    {
        MotorConfig left;
        MotorConfig right;
        uint8_t period_ms;
        const char *name;
    };

    class ActuadorTask
    {
    public:
        static void run(void *pvParameters);
    };
}
