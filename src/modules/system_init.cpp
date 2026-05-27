#include "system_init.h"
#include "../tasks/task_config.h"
#include "../config/global_vars.h"
#include "../config/constants.h"
#include "../config/functions.h"
#include "bf0_hal_i2c.h"
#include "config/pins.h"
#include "lvgl.h"
#include "../ui/native_ui.h"
extern "C"
{
    #include <drivers/pin.h>
}
#include <rtthread.h>
#include "lvgl.h"
#include "littlevgl2rtt.h"
#include "bf0_hal_lcdc.h"
#include "qspi_drivers.h"
#include <string.h>
extern "C"{
    #include "lv_ex_data.h"
}

static void init_gpio_and_hardware1(void)
{
    HAL_PIN_Set(PAD_PA00 + PWR_LED, pin_function(GPIO_A0 + PWR_LED), PIN_PULLDOWN, 1);

    HAL_PIN_Set(PAD_PA00 + JBD_PWR_CTRL, pin_function(GPIO_A0 + JBD_PWR_CTRL), PIN_PULLUP, 1);
    HAL_PIN_Set(PAD_PA00 + Periph3V3_CTRL, pin_function(GPIO_A0 + Periph3V3_CTRL), PIN_PULLUP, 1);
    HAL_PIN_Set(PAD_PA00 + JBD_RESET_EN, pin_function(GPIO_A0 + JBD_RESET_EN), PIN_PULLUP, 1);

    rt_pin_mode(JBD_PWR_CTRL, PIN_MODE_OUTPUT);
    rt_pin_mode(Periph3V3_CTRL, PIN_MODE_OUTPUT);
    rt_pin_mode(JBD_RESET_EN, PIN_MODE_OUTPUT);
    rt_pin_write(JBD_PWR_CTRL, PIN_HIGH);
    rt_pin_write(Periph3V3_CTRL, PIN_HIGH);
    rt_pin_write(JBD_RESET_EN, PIN_HIGH);

}

// 引脚定义已经在constants.h中定�?
void init_gpio_and_hardware(void)
{
    HAL_PIN_Set(PAD_PA00 + PWR_LED, pin_function(GPIO_A0 + PWR_LED), PIN_PULLDOWN, 1);

    //开启电�?
    HAL_PIN_Set(PAD_PA00 + 29, pin_function(GPIO_A0 + 29), PIN_PULLUP, 1);
    HAL_PIN_Set(PAD_PA00 + 30, pin_function(GPIO_A0 + 30), PIN_PULLUP, 1);
    HAL_PIN_Set(PAD_PA00 + 31, pin_function(GPIO_A0 + 31), PIN_PULLUP, 1);
    rt_pin_mode(29, PIN_MODE_OUTPUT);
    rt_pin_mode(30, PIN_MODE_OUTPUT);
    rt_pin_mode(31, PIN_MODE_OUTPUT);
    rt_pin_write(29, PIN_HIGH);
    rt_pin_write(30, PIN_HIGH);
    rt_pin_write(31, PIN_HIGH);

    rt_kprintf("System initializing...\n");
}

/**
 * @brief 初始化显示系统（LCD硬件 + LVGL�?
 */
extern LCDC_HandleTypeDef jbd013;
void init_display_system(void)
{
    littlevgl2rtt_init("lcd");
    LCD_Init(&jbd013);
    lv_ex_data_pool_init();
    rt_kprintf("[Adapter] Display initialization complete\n");
}

void init_buhlmann_algorithm(void)
{
    // Buhlmann减压算法初始�?- 简化版
    rt_kprintf("Buhlmann algorithm initialized\n");
}

void init_ui_and_input(void)
{
    // LVGL输入设备初始�?
    static lv_indev_drv_t indev_drv;
    lv_indev_drv_init(&indev_drv);
    indev_drv.type = LV_INDEV_TYPE_ENCODER;
    indev_drv.read_cb = encoder_read_cb;
    encoder_indev = lv_indev_drv_register(&indev_drv);
    
    // // UI初始�?
    native_ui_init();
    rt_kprintf("UI and input devices initialized\n");
}

void system_init(void)
{
    rt_kprintf("=== System Initialization Started ===\n");
    
    // 按依赖关系顺序进行初始化
    init_gpio_and_hardware1();
    init_display_system();       // 2. 显示系统初始�?
    init_ui_and_input();
    
    rt_kprintf("=== System Initialization Completed ===\n");
}
