#pragma once
#include "driver/ledc.h"
#include "esp_adc/adc_oneshot.h"
#include "driver/gpio.h"

namespace AppConfig
{
    constexpr adc_unit_t LDR_ADC_UNIT = ADC_UNIT_1;
    constexpr adc_channel_t LDR_ADC_CHANNEL = ADC_CHANNEL_6; // GPIO34

    constexpr int ADC_MIN = 1830;
    constexpr int ADC_MAX = 1968;
    constexpr float ANGLE_MIN = -62.9f;
    constexpr float ANGLE_MAX = 58.7f; //48.5
    static constexpr uint16_t ADC_CENTER = 1903;

    constexpr int MOTOR_LEFT_GPIO = 26;
    constexpr int MOTOR_RIGHT_GPIO = 25;

    constexpr unsigned SENSOR_PERIOD_MS = 10;
    constexpr unsigned FILTER_WINDOW_SIZE = 25;
    constexpr float FILTER_ALPHA = 0.23f;

    constexpr unsigned MOTOR_MIN_US = 1000;
    constexpr unsigned MOTOR_MAX_US = 2000;
    constexpr unsigned MOTOR_PWM_FREQ_HZ = 20;
    constexpr ledc_timer_bit_t MOTOR_PWM_RES_BITS = LEDC_TIMER_16_BIT;
    constexpr ledc_timer_t MOTOR_PWM_TIMER = LEDC_TIMER_0;
    constexpr ledc_channel_t MOTOR_PWM_CHANNEL = LEDC_CHANNEL_0;
    constexpr ledc_mode_t MOTOR_PWM_MODE = LEDC_LOW_SPEED_MODE;

    constexpr float PWM_MAX = 2000.0f;
    constexpr float PWM_MIN = 1200.0f;
    constexpr float PWM_BASE_L = 1320.0f;
    constexpr float PWM_BASE_R = 1300.0f;

    // --- COSAS CAMARA
    constexpr float ANGULO_CAMARA = 0.0f;
    constexpr float SETPOINT = 0.0f; 

    /*
    // --- VALORES DE PID ---
    constexpr float KP = -4.5f;
    constexpr float KI = 0.0f;
    constexpr float KD = 0.0f;
    */

    // --- VALORES DE PID CON ZIEGLER - NICHOLS ---
    constexpr float ZN_KC = 0.4f; // Ganancia crítica
    constexpr float ZN_PC = 2.5f; // Periodo de la oscilación 
    constexpr float KP = 6.0f * ZN_KC; //5.0
    constexpr float TI = 0.5f * ZN_PC; //0.35
    constexpr float TD = 0.09f * ZN_PC;; //0.09
    

    // --- COEFICIENTES DISCRETOS METODO BRM ---
    constexpr float T0 = SENSOR_PERIOD_MS / 1000.0f;

    constexpr float Q0 = KP * (1.0f + (T0 / TI) + (TD / T0));
    constexpr float Q1 = -KP * (1.0f + 2.0f * (TD / T0));
    constexpr float Q2 = KP * (TD / T0);
}
