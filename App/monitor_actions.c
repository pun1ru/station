#include "monitor_actions.h"

#include "esp_log.h"

static const char *TAG = "monitor";

/* 没有蜂鸣器：任务丢失和恢复只打日志 */
void MonitorAction_OnTaskEvent(
    MonitorEvent_t event,
    const MonitorTaskConfig_t *config,
    const MonitorTaskStatus_t *status,
    void *context)
{
    (void)status;
    (void)context;

    if (event == MONITOR_EVENT_LOST) {
        ESP_LOGW(TAG, "task lost: %s", (config != NULL && config->name != NULL) ? config->name : "?");
    } else if (event == MONITOR_EVENT_RECOVERED) {
        ESP_LOGI(TAG, "task recovered: %s", (config != NULL && config->name != NULL) ? config->name : "?");
    }
}

void MonitorAction_Poll(void)
{
}
