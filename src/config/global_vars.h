#ifndef GLOBAL_VARS_H
#define GLOBAL_VARS_H

#include "rtthread.h"
#include "lvgl.h"
#include "functions.h"
#include "../modules/EncoderProc.h"

// 前向声明
class Display;
class Buhlmann;
// class QMC6309;
// class AW8692;
// class MAX17043;
// class OPT3001;

// ====== RT-Thread同步对象 ======
// extern rt_sem_t lcd_sema;
extern rt_mutex_t lvglMutex;
extern rt_mutex_t I2CMutex2;  // I2C2 互斥锁 (QMC6309、BMI270、OPT3001)
extern rt_mutex_t I2CMutex3;  // I2C3 互斥锁 (MT3511、线性马达、电池电量检测)
extern rt_sem_t home_update_semaphore;
// ====== 空闲检测相关 ======
extern rt_mq_t activity_queue;

// ====== 硬件对象 ======
// ====== 系统标志 ======
extern uint8_t lvgl_encoder_key_flag;
extern int8_t step;
extern uint8_t warning_flag;
extern uint8_t back_key_flag;
extern uint8_t back_double_click_flag;
extern uint8_t lvgl_flag;
extern uint8_t LED_flag;
extern uint8_t encoderKeyFlag;
extern uint8_t encoder_double_click_flag;  // ENCODER双击标志
extern uint8_t encoderMediumPressFlag;  // 新增：编码器中等长按标志（500ms）
extern uint8_t encoderLongPressFlag;
extern uint8_t encoderPressedState;  // 新增：编码器按键持续按下状态（用于LVGL长按检测）
extern int tab_index;
extern uint8_t mark_hidden_flag;
// ====== 编码器相关 ======
extern encoder_state_t encoder_state;

// ====== 传感器数据 ======
extern float depth;
extern float temp;
extern float press;
extern int compassReading;


// ====== 时间相关 ======
extern uint32_t StartTime;
extern char time_str[10];
// ====== 潜水状态相关 ======
extern bool is_diving_for_buhlmann;  // 是否在潜水中（用于Buhlmann算法计算）
// ====== menu3相关 ======

// ====== lvgl相关 ======
extern lv_indev_t *encoder_indev;

// ====== 任务句柄（用于暂停/恢复）======
extern rt_thread_t lvglTaskHandle;
extern rt_thread_t uiButtonHandlerTaskHandle;
extern rt_thread_t homeUpdateTaskHandle;
extern rt_thread_t ms5837TaskHandle;
extern rt_thread_t mt3511TaskHandle;
extern rt_thread_t bm1270TaskHandle;
extern rt_thread_t ledTaskHandle;
extern rt_thread_t keyDetectionTaskHandle;
extern rt_thread_t qmc6309TaskHandle;
extern rt_thread_t compassPosTaskHandle;
extern rt_thread_t startTimeTaskHandle;
extern rt_thread_t serialRxTaskHandle;
extern rt_thread_t serialProcessTaskHandle;
extern rt_thread_t idleTaskHandle;
extern rt_thread_t buhlmannTaskHandle;
extern rt_thread_t aw8692TaskHandle;
extern rt_thread_t max17043TaskHandle;
extern rt_thread_t opt3001TaskHandle;
// ====== 电源管理相关 ======
extern uint8_t is_screen_off;  // 屏幕是否熄灭（20秒超时）
extern uint8_t enter_hibernate_flag;  // 进入休眠模式标志（按键长按5秒）

// ====== 休眠任务句柄 ======
extern rt_thread_t hibernateTaskHandle;

// ====== 按键检测相关 ======
extern uint8_t enable_double_click_detection;  // 是否启用双击检测（只在特定界面）

// ====== 算法调试功能相关 ======
// #define BUHLMANN_SERIAL_DEBUG 1  // 布尔曼串口调试功能总开关
extern int debug_time_acceleration;  // 调试用时间倍速（只在BUHLMANN_SERIAL_DEBUG模式下有效）

#endif // GLOBAL_VARS_H
