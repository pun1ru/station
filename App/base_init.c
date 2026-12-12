#include "base_init.h"

#include "bsp_timer.h"
#include "bsp_ws2812.h"
#include "system_define.h"
#include "system_instance.h"

#include <stdlib.h>

void Base_Init(void)
{
    BSP_Timer_Init(SYSTEM_CPU_FREQUENCY_MHZ);
    const gpio_num_t pins[] = SYSTEM_OUTPUT_PINS;
    _Static_assert(sizeof(pins) / sizeof(pins[0]) == SYSTEM_OUTPUT_COUNT, "Output pin count");
    _Static_assert(SYSTEM_RELAY_INDEX < SYSTEM_OUTPUT_COUNT, "Relay index");
    for (uint8_t index = 0U; index < SYSTEM_OUTPUT_COUNT; ++index) {
        GpioInstance_t *gpio = &gpio_instances[index];
        gpio->pin.num = pins[index];
        gpio->active_level = index == SYSTEM_RELAY_INDEX ? SYSTEM_RELAY_ACTIVE_LEVEL : BSP_GPIO_LEVEL_HIGH;
        const BSP_GPIO_Config_t config = {
            .pin = gpio->pin,
            .mode = GPIO_MODE_OUTPUT,
            .pull = GPIO_FLOATING,
            .intr = GPIO_INTR_DISABLE,
        };
        if (BSP_GPIO_Init(&config) != BSP_OK) {
            abort();
        }
        BSP_GPIO_Write(&gpio->pin, gpio->active_level == BSP_GPIO_LEVEL_HIGH
                                       ? BSP_GPIO_LEVEL_LOW : BSP_GPIO_LEVEL_HIGH);
    }
    if (BSP_WS2812_Init() != BSP_OK || BSP_WS2812_SetColor(0U, 32U, 0U) != BSP_OK) {
        abort();
    }
}
