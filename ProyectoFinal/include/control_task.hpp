#pragma once
#include <cstdint>
#include "messages.hpp"

namespace App
{
    struct ControlTaskConfig
    {
        float kp;
        //float ki;
        //float kd;
        float Ts;
        float ti;
        float td;

        float q0;
        float q1;
        float q2;

        float angulo_camara;
        float setpoint;

        float output_min;
        float output_max;

        const char *name;
    };

    struct PID_State
    {
        float e_k1;
        float e_k2;

        float output;
    };    

    class ControlTask
    {
        public:
            static void run(void *pvParameters);
        private:

            static float PID_Update(
                ControlTaskConfig &params,
                PID_State &state,
                float setpoint,
                float measurement
            );
    };
    
}
