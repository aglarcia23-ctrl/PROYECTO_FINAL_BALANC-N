#include "actuador_task.hpp"
#include "app_context.hpp"
#include "messages.hpp"
#include "app_config.hpp"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

namespace App
{
    static const char *TAG = "ACTUADOR";
    static void motor_write_pwm(const MotorConfig *cfg, float pulse_us)
    {
        float PWM_PERIOD_US = 1000000.0f / cfg->freq_hz;

        // Limitar rango para la ESC
        if (pulse_us < cfg->min_us)
            pulse_us = cfg->min_us;

        if (pulse_us > cfg->max_us)
            pulse_us = cfg->max_us;


        uint32_t max_duty = (1 << 16) - 1;

        uint32_t duty = (pulse_us * max_duty) / PWM_PERIOD_US;
        
       if (duty > max_duty)
            duty = max_duty;

        ledc_set_duty(cfg->mode, cfg->channel, duty);
        ledc_update_duty(cfg->mode, cfg->channel);
    }

    static void timer_init(void)
    {
        ledc_timer_config_t timer = {};
        timer.speed_mode = LEDC_LOW_SPEED_MODE;        
        timer.timer_num = LEDC_TIMER_0;
        timer.duty_resolution = LEDC_TIMER_16_BIT;
        timer.freq_hz = 20;
        timer.clk_cfg = LEDC_AUTO_CLK;

        ESP_ERROR_CHECK(ledc_timer_config(&timer));
    }

    static void motor_init(const MotorConfig *cfg)
    {   
        ledc_channel_config_t ch_cfg = {};
        ch_cfg.gpio_num = cfg->gpio_num;
        ch_cfg.speed_mode = cfg->mode;
        ch_cfg.channel = cfg->channel;
        ch_cfg.timer_sel = cfg->timer;
        ch_cfg.duty = 0;

        ESP_ERROR_CHECK(ledc_channel_config(&ch_cfg));
    } 

    void ActuadorTask::run(void *pvParameters)
    {
        ESP_LOGI(TAG, "ACTUADOR STARTED");
        auto *cfg = static_cast<DualMotorConfig *>(pvParameters);

        timer_init();

        motor_init(&cfg -> left);
        motor_init(&cfg->right);

        ESP_LOGI(TAG, "INICIALIZACION STARTED");

        motor_write_pwm(&cfg->left, 1000);
        motor_write_pwm(&cfg->right, 1000);

        ESP_LOGI(TAG, "MOTORES INICIALIZADOS");

        ActuadorMsg pwm;

        while (true)
        {
            if (xQueueReceive(g_queues.pwm, &pwm, portMAX_DELAY))
            {   
                motor_write_pwm(&cfg->left, pwm.left);
                motor_write_pwm(&cfg->right, pwm.right);
            }
            vTaskDelay(pdMS_TO_TICKS(cfg->period_ms));
        }
    }
}
