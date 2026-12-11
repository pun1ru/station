#ifndef SYSTEM_INSTANCE_H
#define SYSTEM_INSTANCE_H

#include "CAN_driver.h"
#include "host.h"
#include "monitor.h"
#include "station.h"
#include "task.h"
#include "uart_driver.h"

#define SYSTEM_CAN_INSTANCE_COUNT     1U
#define SYSTEM_UART_INSTANCE_COUNT    1U

enum {
    SYSTEM_CAN1_INDEX = 0U
};

enum {
    SYSTEM_UART_HOST_INDEX = 0U
};

extern CanInstance_t can_instances[SYSTEM_CAN_INSTANCE_COUNT];
extern UartInstance_t uart_instances[SYSTEM_UART_INSTANCE_COUNT];

extern Monitor_t systemMonitor;
extern Station_t systemStation;
extern Host_t hostInstance;
extern LKMotor_t stationJ0Motor;
extern LKMotor_t stationJ1Motor;
extern LKMotor_t stationJ2Motor;
extern MonitorHeartbeat_t can_tx_heartbeat;
extern MonitorHeartbeat_t uart_tx_heartbeat;
extern MonitorHeartbeat_t station_heartbeat;
extern TaskHandle_t MonitorTaskHandle;
extern TaskHandle_t CanTransmitTaskHandle;
extern TaskHandle_t UartTransmitTaskHandle;
extern TaskHandle_t StationTaskHandle;

#endif
