#pragma once
#include "messages.hpp"
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "driver/uart.h"
#include "driver/gpio.h" 


namespace App {

    class camera_UART {
    private:
        // Atributos de hardware
        uart_port_t uart_num;
        gpio_num_t led_pin;
        int buf_size;
        
        // Cola de FreeRTOS
        QueueHandle_t angulo_queue;

        void uartRxTask();
        void procesamientoTask();

    public:
        //--- Constructor con valores por defecto ---
        camera_UART(uart_port_t uartNum = UART_NUM_0, gpio_num_t ledPin = GPIO_NUM_2, int bufSize = 1024);
        
        // --- Método para arrancar la configuración y las tareas ---
        void init();
        
        bool getLatestAngle(float &angleOutput);

        // --- Función para enviar datos a Python ---
        void sendRealAngle(float real_angle);

        // Wrappers estáticos
        static void uartRxTaskWrapper(void* arg);
        static void procesamientoTaskWrapper(void* arg);
    };
}