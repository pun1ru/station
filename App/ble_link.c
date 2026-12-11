#include "ble_link.h"

#include "bsp_ble.h"
#include "esp_log.h"
#include "host.h"
#include "system_define.h"
#include "system_instance.h"

static const char *TAG = "ble_link";

static Host_t bleHost;

/* 以下两个回调都在 NimBLE 主机任务里执行，所以对 bleHost 的接收缓冲不会并发 */
static void BleLink_OnReceive(void *context, const uint8_t *data, uint16_t size)
{
    (void)context;
    Host_OnReceive(&bleHost, data, size);
}

static void BleLink_OnState(void *context, uint8_t connected)
{
    (void)context;
    /* 连上和断开都丢掉半帧，新连接从帧头重新同步 */
    Host_ResetRx(&bleHost);
    ESP_LOGI(TAG, "%s", connected != 0U ? "connected" : "disconnected");
}

static BSP_StatusTypeDef BleLink_Send(void *link, const uint8_t *data, uint16_t size)
{
    (void)link;
    return BSP_BLE_Transmit(data, size);
}

void BleLink_Init(void)
{
    const HostConfig_t host_config = {
        .periph = {.uart = NULL},
        .param = {.state_divider = SYSTEM_BLE_STATE_DIVIDER},
    };
    const BSP_BLE_Config_t ble_config = {
        .device_name = SYSTEM_BLE_DEVICE_NAME,
        .on_receive = BleLink_OnReceive,
        .on_state = BleLink_OnState,
        .context = NULL,
    };

    Host_Init(&bleHost, &host_config, &systemStation);
    if (BSP_BLE_Init(&ble_config) != BSP_OK) {
        ESP_LOGE(TAG, "BLE init failed");
    }
}

void BleLink_Process(void)
{
    if (BSP_BLE_IsConnected() == 0U) {
        return;
    }
    Host_Step(&bleHost, BleLink_Send, NULL);
    BSP_BLE_Poll();
}
