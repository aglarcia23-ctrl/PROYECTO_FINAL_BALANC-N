#include "task_manager.hpp"
#include "app_config.hpp"
#include "app_context.hpp"
#include "messages.hpp"
#include "sensor_task.hpp"
#include "actuador_task.hpp"
#include "control_task.hpp"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_log.h"

namespace App
{

    static const char *TAG = "MANAGER";
    static ManagerTaskConfig manager_cfg =
    {
        .name = "Manager"
    };
    
    static SensorTaskConfig sensor_cfg =
    {
        .unit_id = ADC_UNIT_1,
        .channel = ADC_CHANNEL_6,
        .period_ms = AppConfig::SENSOR_PERIOD_MS,
        .filter_window = AppConfig::FILTER_WINDOW_SIZE,
        .name = "Sensor"
    };

    static DualMotorConfig actuador_cfg =
    {
        .left =
        {
            .gpio_num = AppConfig::MOTOR_LEFT_GPIO,
            .mode = LEDC_LOW_SPEED_MODE,
            .channel = LEDC_CHANNEL_0,
            .timer = LEDC_TIMER_0,
            .resolution = LEDC_TIMER_16_BIT,
            .freq_hz = AppConfig::MOTOR_PWM_FREQ_HZ,
            .min_us = AppConfig::MOTOR_MIN_US,
            .max_us = AppConfig::MOTOR_MAX_US,
            .name = "Left"
        },

        .right =
        {
            .gpio_num = AppConfig::MOTOR_RIGHT_GPIO,
            .mode = LEDC_LOW_SPEED_MODE,
            .channel = LEDC_CHANNEL_1,            
            .timer = LEDC_TIMER_0,            
            .resolution = LEDC_TIMER_16_BIT,
            .freq_hz = AppConfig::MOTOR_PWM_FREQ_HZ,
            .min_us = AppConfig::MOTOR_MIN_US,
            .max_us = AppConfig::MOTOR_MAX_US,
            .name = "Right"
        },
        
        .period_ms = AppConfig::SENSOR_PERIOD_MS,
        .name = "Actuador"
    };

    static ControlTaskConfig control_cfg =
    {
        
        .kp = AppConfig::KP,
        //.ki = AppConfig::KI,
        //.kd = AppConfig::KD,
        .Ts = AppConfig::SENSOR_PERIOD_MS/1000.0f,
        .ti = AppConfig::TI,
        .td = AppConfig::TD,
        
        .q0 = AppConfig::Q0,
        .q1 = AppConfig::Q1,
        .q2 = AppConfig::Q2,

        .angulo_camara = AppConfig::ANGULO_CAMARA,
        .setpoint = AppConfig::SETPOINT,

        .output_min = -500,
        .output_max = 500,
        .name = "Control"
    };

     void TaskManager::run(void *pvParameters)
    {

        ESP_LOGI(TAG, "MANAGER STARTED");

        while (true)
        {
            
            vTaskDelay(pdMS_TO_TICKS(1000));

        }
    }

    void app_tasks_create()
    {
        g_queues.sensor = xQueueCreate(1, sizeof(SensorMsg));
        g_queues.pwm = xQueueCreate(1, sizeof(ActuadorMsg));

        mi_camara.init();

        xTaskCreate(TaskManager::run, manager_cfg.name, 4096, &manager_cfg, 5, &g_handles.manager);
        ESP_LOGI(TAG, "Task manager creado");
        
        xTaskCreate(camera_UART::uartRxTaskWrapper, "uart_rx_task", 4096, &mi_camara, 1, NULL);
        xTaskCreate(camera_UART::procesamientoTaskWrapper, "procesamiento_task", 4096, &mi_camara, 2, NULL);
        ESP_LOGI("TASK", "Tarea vision creada");

        xTaskCreate(ActuadorTask::run, actuador_cfg.name, 4096, &actuador_cfg, 3, &g_handles.actuador);
        ESP_LOGI("TASK", "Tarea actuador creada");

        xTaskCreate(SensorTask::run, sensor_cfg.name, 4096, &sensor_cfg, 4, &g_handles.sensor);
        ESP_LOGI("TASK", "Tarea Sensor creada");

        BaseType_t result;

        result = xTaskCreate(ControlTask::run, control_cfg.name, 4096, &control_cfg, 4, &g_handles.control
        );
        ESP_LOGI("TASK", "Tarea control creada=%d", result);
    }
}
