#ifndef BLE_LINK_H
#define BLE_LINK_H

/* 蓝牙上位机链路：把 BSP 的 BLE 透传通道接到 Host 协议上。
 * 协议帧和 UART 上完全相同（A5 5A 帧头，CRC8 + CRC16），所以同一个上位机程序可以走串口，也可以走蓝牙。
 * BLE 链路有自己的 Host 实例，序号和应答缓存与 UART 链路互不影响。
 *
 * BleLink_Init：必须在 Module_Init 之后调用（Host 要读 Station），并且已经 nvs_flash_init
 * BleLink_Process：由 BLE 发送任务每个周期调用一次，未连接时什么都不发 */
void BleLink_Init(void);
void BleLink_Process(void);

#endif
