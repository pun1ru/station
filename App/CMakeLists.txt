# 板级应用层：实例、通信口登记、电机、模块、任务。本工程专用，不放进 LibSE 子模块
idf_component_register(
    SRCS
        "base_init.c"
        "ble_link.c"
        "comm_init.c"
        "ipc_init.c"
        "module_init.c"
        "monitor_actions.c"
        "motor_init.c"
        "output_init.c"
        "system_instance.c"
        "system_task.c"
        "task_init.c"
    INCLUDE_DIRS "."
    REQUIRES bsp_esp32s3 libse_modules freertos log
)
