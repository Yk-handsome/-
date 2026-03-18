#ifndef QSPI_DRIVERS_H
#define QSPI_DRIVERS_H

#include "bf0_hal_lcdc.h"
#include "rtthread.h"

// LCDC 句柄 (统一使用 jbd013)
extern LCDC_HandleTypeDef jbd013;

// LCD 设备句柄
extern rt_device_t lcd_dev;

// LCD 初始化函数
void LCD_Init(LCDC_HandleTypeDef *hlcdc);
#endif
