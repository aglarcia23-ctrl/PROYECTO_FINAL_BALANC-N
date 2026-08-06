#include "control_task.hpp"
#include "app_config.hpp"
#include "app_context.hpp"
#include "messages.hpp"
#include "camera_UART.hpp"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include <math.h> 

float volatile error;

namespace App
{
    extern camera_UART mi_camara; 
    static const char *TAG = "CONTROL";

    float ControlTask::PID_Update(ControlTaskConfig &params, PID_State &state, float setpoint, float measurement)
    {
        // Calculo de error
        error = setpoint - measurement;

        //Cálculo de la señal de control delta_u(k)
        float delta_u = (params.q0 * error) + (params.q1 * state.e_k1) + (params.q2 * state.e_k2);

        //(Anti-windup)
        if(!((state.output >= params.output_max && delta_u > 0) ||
             (state.output <= params.output_min && delta_u < 0)))
        {
            state.output += delta_u;
        }

        // Saturación final de seguridad
        if(state.output > params.output_max) state.output = params.output_max;
        if(state.output < params.output_min) state.output = params.output_min;

        // Actualización de errores históricos para el siguiente ciclo
        state.e_k2 = state.e_k1;
        state.e_k1 = error;

        return state.output;
    }

    void ControlTask::run(void *pvParameters)
    {
        ESP_LOGI(TAG, "CONTROL TASK STARTED");
        auto *cfg = static_cast<ControlTaskConfig *>(pvParameters);

        PID_State pid_state{};

        // --- Setpoint inicial ---
        float setpoint = 0.0f;
        float angulo_camara = 0.0f; // --- Variable que guarda dato para UART de python ---

        SensorMsg sensor;
        ActuadorMsg pwm;

        // --- SECUENCIA DE ARMADO DE LOS ESC ---
        ESP_LOGI(TAG, "Armando ESCs...");
        pwm.left = AppConfig::MOTOR_MIN_US;  // 1000 µs
        pwm.right = AppConfig::MOTOR_MIN_US; // 1000 µs
        xQueueOverwrite(g_queues.pwm, &pwm);
        
        vTaskDelay(pdMS_TO_TICKS(3000)); 
        ESP_LOGI(TAG, "ESCs Armados. Iniciando lazo de control...");
        printf("Tiempo_ms,Angulo,PWM_L,PWM_R\n");
        while(true)
        {
            
        // --- Lectura de dato de la cámara
            if (mi_camara.getLatestAngle(angulo_camara)) {
                
                // Zona muerta (Deadzone): Evita vibraciones por ruido visual
                if (abs(angulo_camara) > 2.0f) { 
                    setpoint = angulo_camara;
                } else {
                    setpoint = 0.0f; 
                }
            }
            xQueueReceive(g_queues.sensor, &sensor, portMAX_DELAY);
                    
            // --- Enviar el ángulo físico recién medido hacia OpenCV ---
            mi_camara.sendRealAngle(sensor.angle);
            
            
            // --- PID ---
            float control = PID_Update(*cfg, pid_state, setpoint, sensor.angle);
            
            // --- Monitorear angulos y error ---
            //ESP_LOGI(TAG, "Cam: %.2f | Real: %.2f | Err: %.2f", setpoint, sensor.angle, error);

            // --- Mezclador de motores ---
            pwm.left = AppConfig::PWM_BASE_L + control;
            pwm.right = AppConfig::PWM_BASE_R - control;
           
            // --- Saturación PWM ---
            if(pwm.left > AppConfig::PWM_MAX) pwm.left = AppConfig::PWM_MAX;
            if(pwm.left < AppConfig::PWM_MIN) pwm.left = AppConfig::PWM_MIN;

            if(pwm.right > AppConfig::PWM_MAX) pwm.right = AppConfig::PWM_MAX;
            if(pwm.right < AppConfig::PWM_MIN) pwm.right = AppConfig::PWM_MIN;

            // --- Enviar comando a motores ---
            xQueueOverwrite(g_queues.pwm, &pwm );
            uint32_t tiempo_ms = pdTICKS_TO_MS(xTaskGetTickCount());

            // 2. Imprimir: Tiempo, Ángulo, PWM Izquierdo, PWM Derecho

            printf("%lu,%.2f,%.2f,%.2f\n", tiempo_ms, sensor.angle, pwm.left, pwm.right);
            }
        }
    } 
