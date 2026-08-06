#pragma once
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "freertos/event_groups.h"
#include "camera_UART.hpp"


namespace App
{
    struct Handles
    {
        TaskHandle_t sensor{};
        TaskHandle_t control{};
        TaskHandle_t actuador{};
        TaskHandle_t manager{};
    };

    struct Queues
    {
        QueueHandle_t sensor{};
        QueueHandle_t pwm{};
    };

    extern EventGroupHandle_t watchdogEvents;
    extern camera_UART mi_camara;

    extern Handles g_handles;
    extern Queues g_queues;
}
