#include "comm_init.h"

#include "CAN_driver.h"
#include "FreeRTOS.h"
#include "system_define.h"
#include "system_instance.h"
#include "uart_driver.h"

#include <stdlib.h>
#include <string.h>

#if SYSTEM_ENABLE_BLE
#include "bsp_ble.h"
#include "esp_log.h"
#include "host.h"
#include <stdatomic.h>
#include <stdbool.h>

static const char *TAG = "comm_ble";


static atomic_bool ble_ready;

/* 以下两个回调都在 NimBLE 主机任务里执行，所以对 bleHost 的接收缓冲不会并发 */
static void Comm_BleOnReceive(void *context, const uint8_t *data, uint16_t size)
{
    Host_OnReceive(context, data, size);
}

static void Comm_BleOnState(void *context, uint8_t connected)
{
    /* 连上和断开都丢掉半帧，新连接从帧头重新同步 */
    Host_ResetRx(context);
    ESP_LOGI(TAG, "%s", connected != 0U ? "connected" : "disconnected");
}

static BSP_StatusTypeDef Comm_BleSend(void *link, const uint8_t *data, uint16_t size)
{
    (void)link;
    return BSP_BLE_Transmit(data, size);
}

static void Comm_BleStart(void)
{
    const BSP_BLE_Config_t ble_config = {
        .device_name = SYSTEM_BLE_DEVICE_NAME,
        .on_receive = Comm_BleOnReceive,
        .on_state = Comm_BleOnState,
        .context = &bleHost,
    };

    if (BSP_BLE_Init(&ble_config) == BSP_OK) {
        atomic_store(&ble_ready, true);
    } else {
        ESP_LOGE(TAG, "BLE init failed");
    }
}

static void Comm_BleProcess(void)
{
    if (!atomic_load(&ble_ready) || BSP_BLE_IsConnected() == 0U) {
        return;
    }
    Host_Dispatch(&bleHost);
    BSP_BLE_Poll();
}
#endif

/*--------------------------------------登记--------------------------------------*/
/* 外设描述放在这里：引脚、端口、波特率都来自 system_define.h */
static BSP_CAN_Handle_t can1_handle = {
    .tx_pin = SYSTEM_CAN_TX_PIN,
    .rx_pin = SYSTEM_CAN_RX_PIN,
    .bitrate = SYSTEM_CAN_BITRATE,
};

static BSP_UART_Handle_t host_uart_handle = {
    .port = SYSTEM_HOST_UART_PORT,
    .tx_pin = SYSTEM_HOST_UART_TX_PIN,
    .rx_pin = SYSTEM_HOST_UART_RX_PIN,
    .baudrate = SYSTEM_HOST_UART_BAUDRATE,
};

/* 只有发送走队列；接收在 CAN 回调里直接分发，没有接收队列 */
static void Comm_CanRegister(void)
{
    memset(can_instances, 0, sizeof(can_instances));

    can_instances[SYSTEM_CAN1_INDEX].can = &can1_handle;

    CAN_RegisterInstances(can_instances, SYSTEM_CAN_INSTANCE_COUNT);
    if (CANTransmit_QueueInit() != pdPASS) {
        abort();
    }
}

static void Comm_UartRegister(void)
{
    UartInstance_t *host = &uart_instances[SYSTEM_UART_HOST_INDEX];

    memset(host, 0, sizeof(*host));
    host->huart = &host_uart_handle;
    UART_Register(host);
    /* 协议解析器由 Host 模块在 Module_Init 里绑定到这个口 */
}

void Comm_Register(void)
{
    Comm_CanRegister();
    Comm_UartRegister();
#if SYSTEM_ENABLE_BLE
    bleLink.send = Comm_BleSend;
#endif
}

void Comm_Start(void)
{
    BSP_CAN_Start();
    for (uint8_t i = 0U; i < SYSTEM_UART_INSTANCE_COUNT; ++i) {
        (void)UART_StartReceiveEx(&uart_instances[i]);
    }
#if SYSTEM_ENABLE_BLE
    Comm_BleStart();
#endif
}

/*--------------------------------------数据处理--------------------------------------*/
/* CAN、UART 接收都没有数据处理函数：CAN 在 TWAI 回调（CAN_driver.c 的 CAN_OnRxDone）里、
 * UART 在接收任务（uart_driver.c 的 UART_RxTask）里，直接调绑定的回调 */

/* UART 发送：每个口绑定的发送回调在任务里整理数据并发出，没绑的口跳过 */
void Comm_ProcessHostTransmit(void)
{
    UART_MonitorPoll();
    for (uint8_t i = 0U; i < SYSTEM_UART_INSTANCE_COUNT; ++i) {
        UART_DispatchTx(&uart_instances[i]);
    }
#if SYSTEM_ENABLE_BLE
    Comm_BleProcess();
#endif
}

/* 各模块把 CAN 帧放进发送队列，这里取出来发出去；发送失败由 CAN 驱动自己计数
 * 只有一路 CAN，所以直接等这一路的队列；以后加 CAN 要改成队列集或轮询 */
void Comm_ProcessCanTransmit(void)
{
    CanInstance_t *can = &can_instances[SYSTEM_CAN1_INDEX];
    CanTxFrame_t frame;
    TickType_t wait = pdMS_TO_TICKS(TASK_CAN_TRANSMIT_PERIOD_MS);

    //有帧就返回，最多等 TASK_CAN_TRANSMIT_PERIOD_MS，读空就退出
    while (xQueueReceive(can->tx_queue, &frame, wait) == pdPASS) {
        if (frame.extended != 0U) {
            (void)BSP_CAN_SendExtended(frame.can, frame.id, frame.data, frame.length);
        } else {
            (void)BSP_CAN_SendStandard(frame.can, frame.id, frame.data, frame.length);
        }
        wait = 0U;
    }
}
