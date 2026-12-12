#ifndef SYSTEM_DEFINE_H
#define SYSTEM_DEFINE_H

#include <stdint.h>

#define SYSTEM_CPU_FREQUENCY_MHZ      240U

/* 硬件引脚与通信参数：板子接线改动时只改这里
 * ESP32-S3 N16R8 不能用 GPIO26~37（Flash/PSRAM）、19/20（USB），0/3/45/46 是 strapping 脚 */
#define SYSTEM_CAN_TX_PIN             4
#define SYSTEM_CAN_RX_PIN             5
#define SYSTEM_CAN_BITRATE            1000000U

#define SYSTEM_HOST_UART_PORT         1      /* UART_NUM_1 */
#define SYSTEM_HOST_UART_TX_PIN       17
#define SYSTEM_HOST_UART_RX_PIN       18
#define SYSTEM_HOST_UART_BAUDRATE     921600U

/* 蓝牙上位机链路：设为 0 则不启动蓝牙。状态帧每约 100 ms 一组（约 10 Hz、2 KB/s），
 * 留出 Windows BLE 调度和小 MTU 分片余量；串口仍由 HOST_STATE_DIVIDER 保持 100 Hz。 */
#define SYSTEM_ENABLE_BLE             1
#define SYSTEM_BLE_DEVICE_NAME        "station"
#define SYSTEM_BLE_STATE_DIVIDER      50U

#define SYSTEM_RELAY_INDEX            0U
#define SYSTEM_RELAY_ACTIVE_LEVEL     BSP_GPIO_LEVEL_HIGH
#define SYSTEM_OUTPUT_COUNT           8U
#define SYSTEM_OUTPUT_PINS            {6, 7, 8, 9, 10, 11, 12, 13}

/* 监控窗口与通信任务周期，要求 CONFIG_FREERTOS_HZ=1000 */
#define TASK_MONITOR_PERIOD_MS        100U
#define TASK_MONITOR_LOOP_PERIOD_MS   2U
#define TASK_CAN_MONITOR_PERIOD_MS    6U
#define TASK_CAN_TRANSMIT_PERIOD_MS   1U//空闲时等待队列数据的超时时间，实际上是有数据入队列就发送
#define TASK_HOST_TRANSMIT_PERIOD_MS  2U
#define TASK_STATION_PERIOD_MS        2U
#define HOST_STATE_DIVIDER            5U   /* 与 smallOrange 一致：2 ms 任务周期 / 5 = 100 Hz 上报 */
#define MONITOR_CAN_TX_TIMEOUT_MS     20U
#define MONITOR_HOST_TX_TIMEOUT_MS    20U
#define MONITOR_STATION_TIMEOUT_MS    20U

/* 任务栈单位是字节（ESP-IDF 的 xTaskCreate 按字节计，STM32 版是按 4 字节的字计） */
#define TASK_MONITOR_STACK_SIZE       4096U
#define TASK_INIT_STACK_SIZE          4096U
#define TASK_CAN_TRANSMIT_STACK_SIZE  3072U
#define TASK_HOST_TRANSMIT_STACK_SIZE 3072U
#define TASK_STATION_STACK_SIZE       6144U

/* 监控和通信服务优先级高于普通应用任务，便于发现卡死并执行恢复 */
#define TASK_MONITOR_PRIORITY         6U
#define TASK_INIT_PRIORITY            7U
#define TASK_CAN_TRANSMIT_PRIORITY    5U
#define TASK_HOST_TRANSMIT_PRIORITY   2U
#define TASK_STATION_PRIORITY         3U

#endif
