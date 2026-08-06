#pragma once
#include <cstdint>
#include "esp_adc/adc_oneshot.h"

namespace App
{
    struct SensorTaskConfig
    {
        adc_unit_t unit_id; //ADC1 
        adc_channel_t channel; //PIN ADC
        uint32_t period_ms; 
        uint8_t filter_window; //muestras por ventana
        const char *name;
    };

    class SensorTask
    {
    public:
        static void run(void *pvParameters);
    };
}
