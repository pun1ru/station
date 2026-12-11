#include "output_init.h"

static const gpio_num_t output_nums[SYSTEM_OUTPUT_COUNT] = SYSTEM_OUTPUT_PINS;

static BSP_GPIO_Pin_t output_pins[SYSTEM_OUTPUT_COUNT];

static uint8_t output_state;

void Output_Init(void)
{
    for (uint8_t i = 0U; i < SYSTEM_OUTPUT_COUNT; ++i) {
        output_pins[i].num = output_nums[i];
        const BSP_GPIO_Config_t config = {
            .pin = output_pins[i],
            .mode = GPIO_MODE_OUTPUT,
            .pull = GPIO_FLOATING,
            .intr = GPIO_INTR_DISABLE,
        };

        (void)BSP_GPIO_Init(&config);
        BSP_GPIO_Write(&output_pins[i], BSP_GPIO_LEVEL_LOW);
    }
    output_state = 0U;
}

BSP_StatusTypeDef Output_Set(uint8_t index, uint8_t level)
{
    if (index >= SYSTEM_OUTPUT_COUNT) {
        return BSP_ERROR;
    }
    BSP_GPIO_Write(&output_pins[index], level != 0U ? BSP_GPIO_LEVEL_HIGH : BSP_GPIO_LEVEL_LOW);
    if (level != 0U) {
        output_state |= (uint8_t)(1U << index);
    } else {
        output_state &= (uint8_t)~(1U << index);
    }
    return BSP_OK;
}

BSP_StatusTypeDef Output_Toggle(uint8_t index)
{
    if (index >= SYSTEM_OUTPUT_COUNT) {
        return BSP_ERROR;
    }
    return Output_Set(index, (uint8_t)(((output_state >> index) & 1U) == 0U));
}

void Output_SetMask(uint8_t mask)
{
    for (uint8_t i = 0U; i < SYSTEM_OUTPUT_COUNT; ++i) {
        (void)Output_Set(i, (uint8_t)((mask >> i) & 1U));
    }
}

uint8_t Output_GetMask(void)
{
    return output_state;
}
