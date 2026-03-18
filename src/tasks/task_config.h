#ifndef TASK_CONFIG_H
#define TASK_CONFIG_H

#include "rtthread.h"
#include <rtdef.h>
#include <stdint.h>

// ====== 调试功能开关 ======
// 取消注释以启用串口调试功能（倍速、调试输出等）
// #define BUHLMANN_SERIAL_DEBUG

// ====== 任务堆栈大小配置 ======
#define LVGL_TASK_STACK_SIZE               4096
#define UPDATE_HOME_DATE_TASK_STACK_SIZE   4096
#define MS5837_TASK_STACK_SIZE             4096
#define MT3511_READ_TASK_STACK_SIZE        4096
#define LED_BREATHING_TASK_STACK_SIZE      4096
#define KEY_DETECTION_TASK_STACK_SIZE      4096
#define QMC6309_TASK_STACK_SIZE            4096
#define UPDATE_COMPASS_POS_TASK_STACK_SIZE 4096
#define START_TIME_TASK_STACK_SIZE         4096
#define UI_BUTTON_HANDLER_TASK_STACK_SIZE  4096
#define BM1270_TASK_STACK_SIZE             4096
#define SERIAL_RX_TASK_STACK_SIZE          4096
#define SERIAL_PROCESS_TASK_STACK_SIZE     4096
#define IDLE_TASK_STACK_SIZE               2048
#define BUHLMANN_TASK_STACK_SIZE           4096
#define AW8692_TASK_STACK_SIZE             4096
#define MAX17043_TASK_STACK_SIZE           2048
#define OPT3001_TASK_STACK_SIZE            4096

// ====== 任务优先级配置 ======
#define KEY_DETECTION_TASK_PRIORITY        4  // 调整为与LVGL同级 - 按键响应
#define UI_BUTTON_HANDLER_TASK_PRIORITY    4  // 调整为与LVGL同级 - UI按钮处理
#define SERIAL_RX_TASK_PRIORITY            5  // 高优先级 - 串口接收
#define SERIAL_PROCESS_TASK_PRIORITY       4  // 高优先级 - 串口数据处理（需及时处理以更新UI）
#define LVGL_TASK_PRIORITY                 4  // 高优先级 - UI更新
#define MS5837_TASK_PRIORITY               3  // 中高优先级 - 传感器读取
#define BUHLMANN_TASK_PRIORITY             3  // 中高优先级 - Buhlmann算法
#define AW8692_TASK_PRIORITY               2  // 中优先级 - AW8692触觉反馈
#define MAX17043_TASK_PRIORITY             1  // 低优先级 - 电池电量计
#define UPDATE_HOME_DATE_TASK_PRIORITY     2  // 中优先级 - 数据更新
#define MT3511_READ_TASK_PRIORITY          2  // 中优先级 - 传感器读取
#define LED_BREATHING_TASK_PRIORITY        1  // 低优先级 - LED控制
#define QMC6309_TASK_PRIORITY              1  // 低优先级 - 指南针
#define UPDATE_COMPASS_POS_TASK_PRIORITY   1  // 低优先级 - 指南针位置更新
#define START_TIME_TASK_PRIORITY           3  // 低优先级 - 时间管理
#define BM1270_TASK_PRIORITY               1  // 低优先级 - BM1270陀螺仪
#define OPT3001_TASK_PRIORITY               1  // 低优先级 - 环境光传感器
#define IDLE_TASK_PRIORITY                 1  // 低优先级   - 空闲任务
// ====== 任务名称配置 ======
#define LVGL_TASK_NAME                     "LvglTask"
#define UPDATE_HOME_DATE_TASK_NAME         "update_home_date_task"
#define MS5837_TASK_NAME                   "MS5837Task"
#define MT3511_READ_TASK_NAME              "MT3511_Read"
#define LED_BREATHING_TASK_NAME            "LED_Breathing"
#define KEY_DETECTION_TASK_NAME            "Key_detection"
#define QMC6309_TASK_NAME                  "qmc6309Task"
#define UPDATE_COMPASS_POS_TASK_NAME       "updateCompassPosition"
#define START_TIME_TASK_NAME               "startTime"
#define UI_BUTTON_HANDLER_TASK_NAME        "ui_button_handler"
#define BM1270_TASK_NAME                   "bm1270"
#define SERIAL_RX_TASK_NAME                "serial_rx"
#define SERIAL_PROCESS_TASK_NAME           "serial_process"
#define IDLE_TASK_NAME                     "idle_task"
#define BUHLMANN_TASK_NAME                 "buhlmann_task"
#define AW8692_TASK_NAME                   "aw8692Task"
#define MAX17043_TASK_NAME                 "max17043Task"
#define OPT3001_TASK_NAME                  "opt3001Task"

// ====== 任务配置结构体定义 ======
typedef struct {
    const char* taskName;
    uint32_t stackSize;
    rt_uint8_t priority;
} TaskConfig_t;

// ====== 任务配置表 ======
#define TASK_CONFIG_LVGL                  {LVGL_TASK_NAME, LVGL_TASK_STACK_SIZE, LVGL_TASK_PRIORITY}
#define TASK_CONFIG_UPDATE_HOME_DATE      {UPDATE_HOME_DATE_TASK_NAME, UPDATE_HOME_DATE_TASK_STACK_SIZE, UPDATE_HOME_DATE_TASK_PRIORITY}
#define TASK_CONFIG_MS5837                {MS5837_TASK_NAME, MS5837_TASK_STACK_SIZE, MS5837_TASK_PRIORITY}
#define TASK_CONFIG_MT3511_READ           {MT3511_READ_TASK_NAME, MT3511_READ_TASK_STACK_SIZE, MT3511_READ_TASK_PRIORITY}
#define TASK_CONFIG_LED_BREATHING         {LED_BREATHING_TASK_NAME, LED_BREATHING_TASK_STACK_SIZE, LED_BREATHING_TASK_PRIORITY}
#define TASK_CONFIG_KEY_DETECTION         {KEY_DETECTION_TASK_NAME, KEY_DETECTION_TASK_STACK_SIZE, KEY_DETECTION_TASK_PRIORITY}
#define TASK_CONFIG_QMC6309               {QMC6309_TASK_NAME, QMC6309_TASK_STACK_SIZE, QMC6309_TASK_PRIORITY}
#define TASK_CONFIG_UPDATE_COMPASS_POS    {UPDATE_COMPASS_POS_TASK_NAME, UPDATE_COMPASS_POS_TASK_STACK_SIZE, UPDATE_COMPASS_POS_TASK_PRIORITY}
#define TASK_CONFIG_START_TIME            {START_TIME_TASK_NAME, START_TIME_TASK_STACK_SIZE, START_TIME_TASK_PRIORITY}
#define TASK_CONFIG_UI_BUTTON_HANDLER     {UI_BUTTON_HANDLER_TASK_NAME, UI_BUTTON_HANDLER_TASK_STACK_SIZE, UI_BUTTON_HANDLER_TASK_PRIORITY}
#define TASK_CONFIG_BM1270                {BM1270_TASK_NAME, BM1270_TASK_STACK_SIZE, BM1270_TASK_PRIORITY}
#define TASK_CONFIG_SERIAL_RX             {SERIAL_RX_TASK_NAME, SERIAL_RX_TASK_STACK_SIZE, SERIAL_RX_TASK_PRIORITY}
#define TASK_CONFIG_SERIAL_PROCESS        {SERIAL_PROCESS_TASK_NAME, SERIAL_PROCESS_TASK_STACK_SIZE, SERIAL_PROCESS_TASK_PRIORITY}
#define TASK_CONFIG_IDLE                  {IDLE_TASK_NAME, IDLE_TASK_STACK_SIZE, IDLE_TASK_PRIORITY}
#define TASK_CONFIG_BUHLMANN              {BUHLMANN_TASK_NAME, BUHLMANN_TASK_STACK_SIZE, BUHLMANN_TASK_PRIORITY}
#define TASK_CONFIG_AW8692                {AW8692_TASK_NAME, AW8692_TASK_STACK_SIZE, AW8692_TASK_PRIORITY}
#define TASK_CONFIG_MAX17043              {MAX17043_TASK_NAME, MAX17043_TASK_STACK_SIZE, MAX17043_TASK_PRIORITY}
#define TASK_CONFIG_OPT3001               {OPT3001_TASK_NAME, OPT3001_TASK_STACK_SIZE, OPT3001_TASK_PRIORITY}


// ====== 通用配置 ======
#define TASK_CORE_ID_ANY                  RT_THREAD_PRIORITY_MAX - 1  // 可在任意核心运行
#define TASK_CORE_ID_0                    0               // 运行在核心0
#define TASK_CORE_ID_1                    1               // 运行在核心1

// ====== 任务延迟配置 (毫秒) ======
#define KEY_DETECTION_TASK_DELAY_MS       30              // 按键检测任务延迟
#define KEY_DEBOUNCE_DELAY_MS             10              // 按键消抖延迟
#define LED_BREATHING_TASK_DELAY_MS       50              // LED呼吸灯任务延迟
#define START_TIME_TASK_DELAY_MS          100            // 开始时间任务延迟
#define QMC6309_TASK_DELAY_MS             50              // QMC6309任务延迟
#define MS5837_TASK_DELAY_MS              500             // MS5837任务延迟
#define MT3511_TASK_DELAY_MS              100             // MT3511任务延迟 
#define BM1270_TASK_DELAY_MS              20              // BM1270任务延迟
#define LVGL_TASK_DELAY_MS                5               // LVGL任务延迟 (由1ms调整为5ms以减少总线竞争)
#define UPDATE_HOME_DATE_TASK_DELAY_MS    500             // 主页数据更新任务延迟
#define UPDATE_COMPASS_POS_TASK_DELAY_MS  1000            // 指南针位置更新任务延迟
#define UI_BUTTON_HANDLER_TASK_DELAY_MS   20              // UI按钮处理任务延迟
#define SERIAL_RX_TASK_DELAY_MS           5               // 串口接收任务延迟
#define SERIAL_PROCESS_TASK_DELAY_MS      5               // 串口处理任务延迟
#define IDLE_TASK_DELAY_MS                100             // 空闲任务延迟
#define BUHLMANN_TASK_DELAY_MS            1000            // Buhlmann算法任务延迟（固定1秒，与测试工程一致）
#define AW8692_TASK_DELAY_MS              500             // AW8692任务延迟
#define MAX17043_TASK_DELAY_MS            2000            // MAX17043任务延迟 (2秒)
#define OPT3001_TASK_DELAY_MS             100             // OPT3001任务延迟 (100ms)

// ====== 按键检测配置 ======
#define KEY_POWER_OFF_TIMEOUT_MS          3000            // 按键长按关机时间
#define ENCODER_LONG_PRESS_TIMEOUT_MS     1200            // ENCODER按键长按时间
#define ENCODER_MEDIUM_PRESS_TIMEOUT_MS   500             // ENCODER按键中等长按时间（用于menu2/menu3_row_edit）
#define ENCODER_DOUBLE_CLICK_TIMEOUT_MS   250             // ENCODER按键双击检测超时时间
#define BACK_DOUBLE_CLICK_TIMEOUT_MS      500             // BACK按键双击检测超时时间

// ====== LED配置 ======
#define LED_BREATHING_BRIGHTNESS_STEP     50              // LED呼吸灯亮度步进
#define LED_BREATHING_DEFAULT_FREQ        5000            // LED呼吸灯默认频率

// ====== 任务创建辅助宏 ======
#define CREATE_TASK(taskFunction, taskConfig) \
    do { \
        rt_thread_t _thread = rt_thread_create( \
            taskConfig.taskName, \
            taskFunction, \
            NULL, \
            taskConfig.stackSize, \
            taskConfig.priority, \
            10 \
        ); \
        if (_thread != RT_NULL) { \
            rt_thread_startup(_thread); \
        } \
    } while(0)

#define CREATE_TASK_WITH_HANDLE(taskFunction, taskConfig, taskHandle) \
    do { \
        taskHandle = rt_thread_create( \
            taskConfig.taskName, \
            taskFunction, \
            NULL, \
            taskConfig.stackSize, \
            taskConfig.priority, \
            10 \
        ); \
        if (taskHandle != RT_NULL) { \
            rt_thread_startup(taskHandle); \
        } \
    } while(0)

#endif // TASK_CONFIG_H
