#include "base_init.h"

#include "bsp_timer.h"
#include "bsp_ws2812.h"
#include "output_init.h"
#include "system_define.h"

void Base_Init(void)
{
    BSP_Timer_Init(SYSTEM_CPU_FREQUENCY_MHZ);
    configASSERT(BSP_WS2812_Init() == BSP_OK);
    configASSERT(BSP_WS2812_SetColor(0U, 32U, 0U) == BSP_OK);
    Output_Init();
}
