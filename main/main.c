#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "nvs_flash.h"

#include "bsp_wifi.h"
#include "system_define.h"
#include "task_init.h"

static const char *TAG = "station";

/* WiFi 默认关闭，改成 1 打开。蓝牙由 App 的 BleLink 启动，开关在 system_define.h。
 * WiFi 账号密码不要写进源码提交，下面只留占位。 */
#define STATION_ENABLE_WIFI  0
#define STATION_WIFI_SSID    ""
#define STATION_WIFI_PASSWORD ""

#if STATION_ENABLE_WIFI
static void on_wifi_state(void *context, BSP_WiFi_State_t state, uint32_t ip)
{
    (void)context;
    ESP_LOGI(TAG, "wifi state %d ip 0x%08lx", (int)state, (unsigned long)ip);
}
#endif

void app_main(void)
{
    /* WiFi 校准数据和 BLE 配对信息都存在 NVS，必须先初始化 */
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        err = nvs_flash_init();
    }
    ESP_ERROR_CHECK(err);

#if STATION_ENABLE_WIFI
    {
        const BSP_WiFi_Config_t wifi = { .ssid = STATION_WIFI_SSID, .password = STATION_WIFI_PASSWORD, .on_state = on_wifi_state };
        if (BSP_WiFi_Init(&wifi) != BSP_OK) {
            ESP_LOGE(TAG, "WiFi init failed");
        }
    }
#endif

    /* 与原工程一致：由 InitTask 完成整板初始化后自行删除 */
    if (xTaskCreate(InitTask, "InitTask", TASK_INIT_STACK_SIZE, NULL,
                    TASK_INIT_PRIORITY, NULL) != pdPASS) {
        ESP_LOGE(TAG, "InitTask create failed");
    }
}
