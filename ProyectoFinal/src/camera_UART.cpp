#include "camera_UART.hpp"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace App{

// --- CONSTRUCTOR ---
camera_UART::camera_UART(uart_port_t uartNum, gpio_num_t ledPin, int bufSize) 
    : uart_num(uartNum), led_pin(ledPin), buf_size(bufSize) {
    // Inicializamos la cola en el constructor
    angulo_queue = xQueueCreate(1, sizeof(float));
}

// --- INICIALIZACIÓN DE HARDWARE Y TAREAS ---
void camera_UART::init() {
 // --- Inicializacion de la estructura ---
    uart_config_t uart_config = {}; 
    
    // --- Asignacion individual de parametros
    uart_config.baud_rate = 115200;
    uart_config.data_bits = UART_DATA_8_BITS;
    uart_config.parity    = UART_PARITY_DISABLE;
    uart_config.stop_bits = UART_STOP_BITS_1;
    uart_config.flow_ctrl = UART_HW_FLOWCTRL_DISABLE;
    uart_config.source_clk = UART_SCLK_DEFAULT;
    
    // --- Instalacion y configuracion del driver ---
    uart_driver_install(uart_num, buf_size * 2, 0, 0, NULL, 0);
    uart_param_config(uart_num, &uart_config);

    gpio_reset_pin(led_pin);
    gpio_set_direction(led_pin, GPIO_MODE_OUTPUT);

}


// --- WRAPPERS ESTÁTICOS ---
void camera_UART::uartRxTaskWrapper(void* arg) {
    camera_UART* instance = static_cast<camera_UART*>(arg);
    instance->uartRxTask();
}

void camera_UART::procesamientoTaskWrapper(void* arg) {
    camera_UART* instance = static_cast<camera_UART*>(arg);
    instance->procesamientoTask();
}

// --- Tarea de recibir dato ---
void camera_UART::uartRxTask() {
    uint8_t* data = (uint8_t*) malloc(buf_size);
    char str_buffer[20];
    int buffer_idx = 0;
    bool receiving = false;

    while (true) {
        int rxBytes = uart_read_bytes(uart_num, data, buf_size, 20 / portTICK_PERIOD_MS);
        if (rxBytes > 0) {
            for (int i = 0; i < rxBytes; i++) {
                char c = (char)data[i];
                if (c == '<') {
                    receiving = true;
                    buffer_idx = 0;
                } else if (c == '>' && receiving) {
                    receiving = false;
                    str_buffer[buffer_idx] = '\0';
                    
                    float angulo_actual = atof(str_buffer);
                    xQueueOverwrite(angulo_queue, &angulo_actual);
                } else if (receiving && buffer_idx < sizeof(str_buffer) - 1) {
                    str_buffer[buffer_idx++] = c;
                }
            }
        }
        
    }
    free(data);
}

// --- Tarea de prender LED ---
void camera_UART::procesamientoTask() {
    float angulo_recibido = 0.0;

    while (true) {
        if (xQueuePeek(angulo_queue, &angulo_recibido, 10 / portTICK_PERIOD_MS) == pdPASS) {
            int angulo_entero = (int)angulo_recibido;
            
            if (angulo_entero == 0) {
                gpio_set_level(led_pin, 1);
                //printf("angulo de 0\n");
            } else {
                gpio_set_level(led_pin, 0);
            }
        }
        vTaskDelay(10 / portTICK_PERIOD_MS);
    }
}

// --- nviar dato por UART a python ---
void camera_UART::sendRealAngle(float real_angle) {
    //printf("R:%.2f\n", real_angle);
}

// --- Metodo auxiliar para el controlador ---
bool camera_UART::getLatestAngle(float &angleOutput) {
    return (xQueuePeek(angulo_queue, &angleOutput, 0) == pdPASS); //xQueuePeek para leer el ángulo sin borrarlo de la cola
}
}