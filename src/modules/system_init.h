#ifndef SYSTEM_INIT_H
#define SYSTEM_INIT_H

#ifdef __cplusplus
extern "C" {
#endif

#include "rtthread.h"

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

// 分模块初始化函数声明
void init_gpio_and_hardware(void);
void init_display_system(void);
void init_buhlmann_algorithm(void);
void init_ui_and_input(void);

// 主初始化函数声明
void system_init(void);

#endif

#endif // SYSTEM_INIT_H
