#include "app_config.hpp"
#include "app_context.hpp"
#include "messages.hpp"
#include "sensor_task.hpp"
#include "task_manager.hpp"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_log.h"

extern "C" void app_main(void)
{
    vTaskDelay(pdMS_TO_TICKS(5000));
    
    printf("Antes de crear tareas\n");
    App::app_tasks_create();
    printf("Despues de crear tareas\n");

    ESP_LOGI("MAIN", "SYSTEM STARTED");
}
