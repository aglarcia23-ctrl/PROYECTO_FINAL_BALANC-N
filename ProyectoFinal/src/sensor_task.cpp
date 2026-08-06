#include "sensor_task.hpp"
#include "app_config.hpp"
#include "app_context.hpp"
#include "messages.hpp"
#include "control_task.hpp"

#include "esp_log.h"
#include "esp_adc/adc_oneshot.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

namespace App
{
    //static const char *TAG = "SENSOR";

    static uint16_t median_u16(uint16_t *v, uint8_t n)
    {

        // bubble sort simple 
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (v[j] < v[i])
            {
                uint16_t tmp = v[i];
                v[i] = v[j];
                v[j] = tmp;
            }
        }
    }
    uint32_t prom = 0;
    for (uint8_t i = 0; i < n; i++)
    {
        prom += v[i];
    }

    return prom/n;
    }
    /// --- Filtro de promedio ---
    /*static uint16_t average_filter(uint16_t *v, uint8_t n)
    {
        uint32_t sum = 0;


        for(uint8_t i = 0; i < n; i++)
        {
            sum += v[i];
        }


        return (uint16_t)(sum / n);
    }*/

    float adc_to_angle(uint16_t ADC)
    {
        return (ADC - AppConfig::ADC_MIN) * (AppConfig::ANGLE_MAX - AppConfig::ANGLE_MIN) / 
                (float)(AppConfig::ADC_MAX - AppConfig::ADC_MIN) + AppConfig::ANGLE_MIN;
    }

    static float low_pass_filter(float input, float &state, bool &first_sample)
{

    if(first_sample)
    {
        state = input;
        first_sample = false;
    }
    else
    {
        state =
            AppConfig::FILTER_ALPHA * input +
            (1.0f - AppConfig::FILTER_ALPHA) * state;
    }
    return state;
}

    
    void SensorTask::run(void *pvParameters)
    {
        auto *cfg = static_cast<SensorTaskConfig *>(pvParameters);

        adc_oneshot_unit_handle_t adc_handle;
        adc_oneshot_unit_init_cfg_t unit_cfg = {};
        unit_cfg.unit_id = cfg->unit_id; 
        ESP_ERROR_CHECK(adc_oneshot_new_unit(&unit_cfg, &adc_handle));

        adc_oneshot_chan_cfg_t chan_cfg = { .atten = ADC_ATTEN_DB_12, .bitwidth = ADC_BITWIDTH_12 };
        ESP_ERROR_CHECK(adc_oneshot_config_channel(adc_handle, cfg->channel, &chan_cfg));
        
        uint8_t n = cfg->filter_window;
        uint16_t samples[n];

        float angle_filtered = 0.0f;
        bool first_sample = true;

        TickType_t lastWakeTime = xTaskGetTickCount();

        
        while (true)
        {

            // tomar muestras ADC
            for (int i = 0; i < n; i++)
            {
                int raw = 0;
                ESP_ERROR_CHECK(adc_oneshot_read(adc_handle, cfg->channel, &raw));
                samples[i] = (uint16_t)raw;
            }

            // --- Filtro de mediana ---
            uint16_t ADC = median_u16(samples, n);

            // ángulo 
            float angle_deg = adc_to_angle(ADC);

            angle_filtered = low_pass_filter(angle_deg, angle_filtered, first_sample);

            // preparar mensaje
            SensorMsg msg;
            msg.filtered = ADC;
            msg.angle = angle_filtered;
            msg.tick = xTaskGetTickCount();

            //Enviar a cola
            xQueueOverwrite(g_queues.sensor,&msg);

           //ESP_LOGI(TAG, "ACTUAL_ANGLE=%.2f | ADC =%d", angle_filtered, ADC);
           //ESP_LOGI(TAG, "Angulo=%d", angulo_camara);

            
            TickType_t delay_ticks = pdMS_TO_TICKS(cfg->period_ms);

            if (delay_ticks == 0)
            {
                delay_ticks = 1;
            }

            // Periodo de muestreo
            vTaskDelayUntil(&lastWakeTime, delay_ticks);
        }
    }
}
