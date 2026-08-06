#pragma once
#include <cstdint>

namespace App
{

    struct SensorMsg
    {
        uint16_t filtered;
        float angle;
        uint32_t tick;
    };

    struct ActuadorMsg
    {
        float left;
        float right;
    };

}
