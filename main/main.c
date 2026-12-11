#include <stdio.h>

#include "bsp_timer.h"
#include "bsp_gpio.h"
#include "CAN_driver.h"
#include "uart_driver.h"

/* 临时冒烟测试：只为确认 BSP 四个模块能编译并链接，引脚号为占位，接线后再改 */
static UART_HandleTypeDef huart1 = {
    .port = UART_NUM_1, .tx_pin = GPIO_NUM_17, .rx_pin = GPIO_NUM_18, .baudrate = 115200,
};
static UartInstance_t uart1 = { .huart = &huart1 };

static FDCAN_HandleTypeDef hcan1 = {
    .tx_pin = GPIO_NUM_4, .rx_pin = GPIO_NUM_5, .bitrate = 1000000,
};
static CanInstance_t can_instances[1] = { { .can = &hcan1 } };

static void on_uart_rx(void *ctx, const uint8_t *data, uint16_t size)
{
    (void)ctx; (void)data; (void)size;
}

void app_main(void)
{
    const BSP_GPIO_Pin_t led = { .num = GPIO_NUM_2 };
    const BSP_GPIO_Config_t led_cfg = {
        .pin = led, .mode = GPIO_MODE_OUTPUT, .pull = GPIO_FLOATING, .intr = GPIO_INTR_DISABLE,
    };
    uint32_t cnt = 0;

    BSP_Timer_Init(0);
    (void)BSP_GPIO_Init(&led_cfg);

    UART_Register(&uart1);
    (void)UART_BindRx(&uart1, on_uart_rx, NULL, NULL);
    UART_StartReceive(&uart1);

    CAN_RegisterInstances(can_instances, 1);
    (void)CANTransmit_QueueInit();
    can_bsp_init();

    BSP_GPIO_Toggle(&led);
    printf("dt=%f t=%f\n", BSP_Timer_GetDeltaT(&cnt), BSP_Timer_GetTimeline_ms());
}
