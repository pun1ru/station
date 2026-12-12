#include "system_instance.h"

#include "system_define.h"

/*--------------------------------------通信实例--------------------------------------*/
GpioInstance_t gpio_instances[SYSTEM_OUTPUT_COUNT];
CanInstance_t can_instances[SYSTEM_CAN_INSTANCE_COUNT];
UartInstance_t uart_instances[SYSTEM_UART_INSTANCE_COUNT];

/*--------------------------------------模块实例--------------------------------------*/
Monitor_t systemMonitor;
Station_t systemStation;
Host_t hostInstance;
#if SYSTEM_ENABLE_BLE
Host_t bleHost;
HostLink_t bleLink;
#endif

LKMotor_t stationJ0Motor;
LKMotor_t stationJ1Motor;
LKMotor_t stationJ2Motor;

/*--------------------------------------任务实例--------------------------------------*/
MonitorHeartbeat_t can_tx_heartbeat;
MonitorHeartbeat_t host_tx_heartbeat;
MonitorHeartbeat_t station_heartbeat;

TaskHandle_t MonitorTaskHandle;
TaskHandle_t CanTransmitTaskHandle;
TaskHandle_t HostTransmitTaskHandle;
TaskHandle_t StationTaskHandle;
