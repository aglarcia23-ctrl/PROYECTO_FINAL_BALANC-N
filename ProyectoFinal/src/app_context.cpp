#include "app_context.hpp"
namespace App
{
    Handles g_handles;
    Queues g_queues;
    camera_UART mi_camara(UART_NUM_0, GPIO_NUM_2, 1024);
}
