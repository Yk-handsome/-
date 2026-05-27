#ifndef SYSTEM_TASKS_H
#define SYSTEM_TASKS_H

#ifdef __cplusplus
extern "C" {
#endif

#include "rtthread.h"

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#include "config/pins.h"

// 外部声明的全局变量
extern uint8_t encoderKeyFlag;
extern uint8_t LED_flag;
extern uint32_t StartTime;
extern uint8_t back_key_flag;
#endif

#ifdef __cplusplus
extern "C" {
#endif

// 系统任务函数声明
void key_detection(void *pvParameters);
void notify_user_activity(void);      // 通知用户活动
void ui_button_handler_task(void *parameter);

// 休眠模式相关
void enter_hibernate_mode(void);
void check_hibernate_wakeup_condition(void);

#ifdef __cplusplus
}
#endif

#endif // SYSTEM_TASKS_H
