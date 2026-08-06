#pragma once
#include <cstdint>

namespace App
{
    struct ManagerTaskConfig
    {
        const char *name;
    };
    
    class TaskManager
    {
    public:
        static void run(void *pvParameters);
    };

    void app_tasks_create();
}
