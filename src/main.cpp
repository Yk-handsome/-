#include "rtthread.h"
#include "rtdevice.h"
#include "drv_io.h"
#include "stdio.h"
#include "string.h"
#include "lvgl.h"
#include "modules/system_init.h"
#include "bf0_hal_rcc.h"
#include "tasks/system_tasks.h"
#include <drivers/pm.h>
#include "drivers/rt_drv_pwm.h"
#include <rthw.h>
#include "modules/mem_debug.h"  
#include "start_task.h"

int main(void)
{
  // 系统初始化（包含显示系统）
  system_init();
  // 初始化信号量和创建所有任务
  start_task_init();
  while(1)
  {
    // rt_kprintf("run\n");
    mem_debug_print();
    rt_thread_mdelay(1000);
  }
  return RT_EOK;
}

/*剩余栈空间调试*/
//UBaseType_t remaining = uxTaskGetStackHighWaterMark(NULL);
//Serial.printf("WARNING: ui_button_handler_task stack low: %u bytes\n", remaining);
//https://github.com/Yk-handsome/new.git
//http://192.168.8.104:3000/NEXO/JBD013.git
//arm-none-eabi-size build_sf32lb52-lcd_n16r8_hcpu/main.elf
//rt_kprintf("GPTIM Clock0 Freq: %d Hz\n", HAL_RCC_GetPCLKFreq(0,RCC_MOD_GPTIM1));
//rt_kprintf("GPTIM Clock1 Freq: %d Hz\n", HAL_RCC_GetPCLKFreq(1,RCC_MOD_GPTIM1));
