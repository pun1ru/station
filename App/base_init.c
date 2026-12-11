#include "base_init.h"

#include "bsp_timer.h"
#include "output_init.h"
#include "system_define.h"

void Base_Init(void)
{
    BSP_Timer_Init(SYSTEM_CPU_FREQUENCY_MHZ);
    Output_Init();
}
