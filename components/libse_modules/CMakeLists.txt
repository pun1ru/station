# LibSE 子模块里 App 用到的算法、电机驱动和功能模块，不改动子模块根目录
# 不包含：遥控器(DT7/VT13)、裁判系统、WS2812、蜂鸣器、Arm/Gimbal 等本工程不用的模块
set(LIBSE ${CMAKE_CURRENT_LIST_DIR}/../LibSE)

idf_component_register(
    SRCS
        "${LIBSE}/Drivers/Motor/Motor.c"
        "${LIBSE}/Drivers/Motor/LKMotor/LKMotor.c"
        "${LIBSE}/Module/Station/station.c"
        "${LIBSE}/Module/Station/station_dynamics.c"
        "${LIBSE}/Module/Station/station_jointctrl.c"
        "${LIBSE}/Module/Station/station_kinematics.c"
        "${LIBSE}/Module/Host/host.c"
        "${LIBSE}/Module/Host/host_station.c"
        "${LIBSE}/Module/Monitor/monitor.c"
        "${LIBSE}/Module/Arm/arm_dynamics.c"
        "${LIBSE}/Algorithm/Kinematics/dh.c"
        "${LIBSE}/Algorithm/Control/PID/pid.c"
        "${LIBSE}/Algorithm/Math/algorism.c"
        "${LIBSE}/Algorithm/Dynamics/tcp_force.c"
        "${LIBSE}/Algorithm/Dynamics/tcp_force6.c"
        "${LIBSE}/Algorithm/Dynamics/tcp_force7.c"
    INCLUDE_DIRS
        "${LIBSE}/Drivers/Motor"
        "${LIBSE}/Drivers/Motor/LKMotor"
        "${LIBSE}/Module/Station"
        "${LIBSE}/Module/Host"
        "${LIBSE}/Module/Monitor"
        "${LIBSE}/Module/Arm"
        "${LIBSE}/Algorithm/Kinematics"
        "${LIBSE}/Algorithm/Control/PID"
        "${LIBSE}/Algorithm/Math"
        "${LIBSE}/Algorithm/Dynamics"
    REQUIRES
        bsp_esp32s3 freertos esp_timer log
)

# 这些源码按 Keil/ARM 工程写成，IDF 的 -Werror 会把它们的告警当错误。
# 对本组件放宽为只提示，告警仍会显示在编译输出里。
target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-error)

target_compile_definitions(${COMPONENT_LIB} PUBLIC HOST_STATION_ONLY=1)
