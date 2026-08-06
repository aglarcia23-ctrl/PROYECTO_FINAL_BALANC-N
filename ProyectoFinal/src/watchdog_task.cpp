/*#include "button_task.hpp"
#include "app_context.hpp"
#include "messages.hpp"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"

namespace App
{
    static const char *TAG = "BUTTON";

    struct Debounce
    {
        int last_raw;
        int stable;
        uint8_t count;
    };

    static bool debounce(uint8_t gpio, Debounce &db, bool &level_pressed)
{
    int raw = gpio_get_level(static_cast<gpio_num_t>(gpio));

    bool changed = false;

    // Contar lecturas consecutivas iguales
    if (raw == db.last_raw)
    {
        if (db.count < 3)
        {
            db.count++;
        }
    }
    else
    {
        db.count = 0;
        db.last_raw = raw;
    }

    // Nuevo estado estable confirmado
    if (db.count >= 3 && db.stable != raw)
    {
        db.stable = raw;
        changed = true;
    }

    // Botón activo en LOW
    level_pressed = (db.stable == 0);

    return changed;
}

    void ButtonTask::run(void *pvParameters)
    {
        auto *cfg = static_cast<ButtonTaskConfig *>(pvParameters);

        gpio_reset_pin(static_cast<gpio_num_t>(cfg->gpio));
        gpio_set_direction(static_cast<gpio_num_t>(cfg->gpio), GPIO_MODE_INPUT);
        gpio_set_pull_mode(static_cast<gpio_num_t>(cfg->gpio), GPIO_PULLUP_ONLY);

        Debounce db;
        int initial = gpio_get_level((gpio_num_t)cfg->gpio);
        db.last_raw = initial;
        db.stable = initial;
        db.count = 0;
        bool pressed = false;

        bool last_sent = false;
        while (true)
        {
            // IMPLEMENTAR TAREA :)
            bool changed = debounce(cfg->gpio, db, pressed);


        if (changed)
        {
            ButtonMsg msg;
            msg.type = cfg->event_type;
            msg.pressed = pressed;
            msg.tick = xTaskGetTickCount();

            xQueueSend(g_queues.buttons, &msg, portMAX_DELAY);

            ESP_LOGI(TAG,
                     "Button %s -> %s",
                     cfg->name,
                     pressed ? "PRESSED" : "RELEASED");

            last_sent = pressed;
        }

            vTaskDelay(pdMS_TO_TICKS(cfg->poll_ms));
        }
    }
}*/
