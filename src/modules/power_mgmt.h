/**
 * @file power_mgmt.h
 * @brief 电源管理模块 - 关机、休眠、RGB灯控制
 * @author Sifli Technology
 * @date 2026-02-08
 */

#ifndef POWER_MGMT_H
#define POWER_MGMT_H

#include "rtthread.h"
#include <rtdevice.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 初始化RGB LED
 */
void rgb_led_init(void);

/**
 * @brief 设置RGB灯颜色
 * @param color 颜色值 (RGB格式，如 0xFF0000 为红色)
 */
void rgb_led_set_color(uint32_t color);

/**
 * @brief 初始化按钮和休眠功能
 */
void button_and_hibernate_init(void);

/**
 * @brief 进入休眠模式
 */
void enter_hibernate_mode(void);

/**
 * @brief 检查休眠唤醒条件
 */
void check_hibernate_wakeup_condition(void);

#ifdef __cplusplus
}
#endif

#endif // POWER_MGMT_H

