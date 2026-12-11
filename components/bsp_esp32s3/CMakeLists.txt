# LibSE 子模块里 BSP/ESP32S3 的 ESP-IDF 组件包装，不改动子模块根目录
set(BSP_DIR ${CMAKE_CURRENT_LIST_DIR}/../LibSE/BSP/ESP32S3)

idf_component_register(
    SRCS
        "${BSP_DIR}/GPIO/bsp_gpio.c"
        "${BSP_DIR}/Timer/bsp_timer.c"
        "${BSP_DIR}/CAN/CAN_driver.c"
        "${BSP_DIR}/UART/uart_driver.c"
        "${BSP_DIR}/bsp_compat.c"
        "${BSP_DIR}/BLE/bsp_ble.c"
        "${BSP_DIR}/WIFI/bsp_wifi.c"
        "${BSP_DIR}/WS2812/bsp_ws2812.c"
    INCLUDE_DIRS
        "${BSP_DIR}"
        "${BSP_DIR}/.."
        "${BSP_DIR}/GPIO"
        "${BSP_DIR}/Timer"
        "${BSP_DIR}/CAN"
        "${BSP_DIR}/UART"
        "${BSP_DIR}/freertos_compat"
        "${BSP_DIR}/BLE"
        "${BSP_DIR}/WIFI"
        "${BSP_DIR}/WS2812"
    REQUIRES
        esp_driver_gpio esp_driver_uart esp_driver_twai esp_driver_rmt esp_timer
        esp_hw_support esp_common freertos log
        bt esp_wifi esp_netif esp_event nvs_flash
    PRIV_REQUIRES
        esp_system
)
