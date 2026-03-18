/**
 * @file qspi_drivers.cpp
 * @brief JBD013 LCD QSPI 驱动 (移植自 RT-Thread 参考代码)
 *
 * 移植自: 用来移植参考的rtt的qspi驱动/main.c
 * 引脚: PA02-PA08 (LCDC1)
 */

#include "qspi_drivers.h"
#include "bf0_hal_lcdc.h"
#include "bf0_hal_pinmux.h"
#include "config/pins.h"
#include <rtthread.h>
#include <drivers/pin.h>
#include <board.h>
#include "string.h"
#include "mem_section.h"
#include "global_vars.h"

/* 获取屏幕宽高宏定义 */
#define FB_WIDTH  640
#define FB_HEIGHT 480

#define FB_COLOR_FORMAT RTGRAPHIC_PIXEL_FORMAT_RGB565

#define FB_TOTAL_BYTES (FB_WIDTH * FB_HEIGHT)
#define JBD_CMD_WRITE      0x62
#define JBD_ADDR_EXPANSION 4    // 1个字节的逻辑地址需要扩展为4个字节的物理Buffer
#define HEADER_SIZE        20   // 4(CMD) + 12(ADDR) + 4(DUMMY)

/* 定义显存 Buffer (必须放在特定内存段以支持 DMA) */
// REVERTED: Re-enabled the global lcd_buffer definition as in "前者代码"
L2_NON_RET_BSS_SECT_BEGIN(frambuf)
L2_NON_RET_BSS_SECT(frambuf, ALIGN(64) static uint8_t lcd_buffer[FB_TOTAL_BYTES]);
L2_NON_RET_BSS_SECT_END

// LCDC 句柄 (统一使用 jbd013)
LCDC_HandleTypeDef jbd013;

/* LCD 设备句柄 */
rt_device_t lcd_dev = RT_NULL; // Global device handle, may be used by LvGL's display_api.h

/* 回调上下文：用于在回调中传递行号等信息 */
typedef struct {
    uint16_t current_row;
    uint16_t total_rows;
    uint8_t *buffer_ptr;
    uint32_t buffer_len;
} lcdc_tx_context_t;

/**
 * @brief LCDC 传输完成回调函数 (移植核心)
 *
 * 关键：参考代码使用 rt_device_set_tx_complete 注册此回调
 * 回调中释放信号量，表示单次传输完成
 */
// static rt_err_t lcd_flush_done(rt_device_t dev, void *buffer)
// {
//     (void)dev;
//     (void)buffer;
//     rt_sem_release(lcd_sema);
//     return RT_EOK;
// }

/**
 * @brief 初始化 LCDC 和 QSPI 引脚 (完全照搬参考代码)
 */
void LCD_Init(LCDC_HandleTypeDef *hlcdc)
{
    rt_kprintf("Initializing LCDC and QSPI pins...\n");

    // LCDC 配置 (完全参考 RTT 代码)
    LCDC_InitTypeDef lcdc_int_cfg =
    {
        .lcd_itf = LCDC_INTF_SPI_DCX_4DATA,    // 4线SPI模式 (QSPI)
        .freq = 16000000,                       // 16MHz 时钟
        .color_mode = LCDC_PIXEL_FORMAT_RGB565, // RGB565 格式
        .cfg =
        {
            .spi =
            {
                .dummy_clock = 0,
                .syn_mode = HAL_LCDC_SYNC_VER,
                .vsyn_polarity = 1,
                .vsyn_delay_us = 0,
                .hsyn_num = 0,
            },
        },
    };

    // 初始化 LCDC 句柄
    memcpy(&hlcdc->Init, &lcdc_int_cfg, sizeof(LCDC_InitTypeDef));
    hlcdc->Instance = LCDC1;
    HAL_LCDC_Init(hlcdc);

    // 配置 LCDC 引脚 (PA02-PA08) - 完全参考 RTT 代码
    HAL_PIN_Set(PAD_PA02, LCDC1_SPI_TE, PIN_NOPULL, 1);
    HAL_PIN_Set(PAD_PA03, LCDC1_SPI_CS, PIN_NOPULL, 1);
    HAL_PIN_Set(PAD_PA04, LCDC1_SPI_CLK, PIN_NOPULL, 1);
    HAL_PIN_Set(PAD_PA05, LCDC1_SPI_DIO0, PIN_NOPULL, 1);
    HAL_PIN_Set(PAD_PA06, LCDC1_SPI_DIO1, PIN_NOPULL, 1);
    HAL_PIN_Set(PAD_PA07, LCDC1_SPI_DIO2, PIN_NOPULL, 1);
    HAL_PIN_Set(PAD_PA08, LCDC1_SPI_DIO3, PIN_NOPULL, 1);

    rt_kprintf("LCDC configuration complete\n");
}

