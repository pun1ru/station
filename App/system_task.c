#include "system_task.h"

#include "FreeRTOS.h"
#include "ble_link.h"
#include "comm_init.h"
#include "monitor_actions.h"
#include "system_define.h"
#include "system_instance.h"
#include "task.h"

#define TASK_MONITOR_EVALUATE_DIVIDER   (TASK_MONITOR_PERIOD_MS / TASK_MONITOR_LOOP_PERIOD_MS)
#define TASK_CAN_MONITOR_DIVIDER        (TASK_CAN_MONITOR_PERIOD_MS / TASK_MONITOR_LOOP_PERIOD_MS)

void MonitorTask(void *argument)
{
    TickType_t last_wake;
    TickType_t loop_period = pdMS_TO_TICKS(TASK_MONITOR_LOOP_PERIOD_MS);
    uint8_t evaluate_divider = 0U;
    uint8_t can_monitor_divider = 0U;

    (void)argument;
    last_wake = xTaskGetTickCount();

    for (;;)
    {
        Monitor_Collect(&systemMonitor);
        //can检查，恢复
        if (++can_monitor_divider >= TASK_CAN_MONITOR_DIVIDER)
        {
            can_monitor_divider = 0U;
            CAN_MonitorPoll();
        }

        if (++evaluate_divider >= TASK_MONITOR_EVALUATE_DIVIDER)
        {
            evaluate_divider = 0U;
            (void)Monitor_Evaluate(&systemMonitor);
            MonitorAction_Poll();
        }

        vTaskDelayUntil(&last_wake, loop_period);
        if ((TickType_t)(xTaskGetTickCount() - last_wake) >= loop_period)
        {
            last_wake = xTaskGetTickCount();
        }
    }
}

void CanTransmitTask(void *argument)
{
    (void)argument;

    for (;;)
    {
        Comm_ProcessCanTransmit();
        Monitor_Heartbeat(can_tx_heartbeat);
    }
}

void UartTransmitTask(void *argument)
{
    TickType_t last_wake;

    (void)argument;
    last_wake = xTaskGetTickCount();

    for (;;)
    {
        UART_MonitorPoll();
        Comm_ProcessUartTransmit();
#if SYSTEM_ENABLE_BLE
        BleLink_Process();
#endif
        Monitor_Heartbeat(uart_tx_heartbeat);
        vTaskDelayUntil(&last_wake, pdMS_TO_TICKS(TASK_UART_TRANSMIT_PERIOD_MS));
    }
}

void StationTask(void *argument)
{
    TickType_t last_wake;

    (void)argument;
    last_wake = xTaskGetTickCount();

    for (;;)
    {
        /* 没有遥控器：状态机停在 Station_Init 给的 STATION_PROTECTED，状态切换由后续的上位机或 BLE 指令接入 */
        Monitor_CycleBegin(station_heartbeat);
        Station_Run(&systemStation);
        Monitor_CycleEnd(station_heartbeat);
        Monitor_Heartbeat(station_heartbeat);
        vTaskDelayUntil(&last_wake, pdMS_TO_TICKS(TASK_STATION_PERIOD_MS));
        if ((TickType_t)(xTaskGetTickCount() - last_wake) >=
            pdMS_TO_TICKS(TASK_STATION_PERIOD_MS))
        {
            last_wake = xTaskGetTickCount();
        }
    }
}
