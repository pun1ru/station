#ifndef OUTPUT_INIT_H
#define OUTPUT_INIT_H

#include <stdint.h>

#include "bsp_gpio.h"
#include "system_define.h"

/* 8 路电平输出：只靠 BSP GPIO 接口，不碰 ESP-IDF 的 gpio 头文件 */
void Output_Init(void);
/* index 0 ~ SYSTEM_OUTPUT_COUNT-1，level 非 0 为高；index 越界返回 BSP_ERROR */
BSP_StatusTypeDef Output_Set(uint8_t index, uint8_t level);
BSP_StatusTypeDef Output_Toggle(uint8_t index);
/* 低 8 位对应 0~7 路，一次写完 */
void Output_SetMask(uint8_t mask);
uint8_t Output_GetMask(void);

#endif
