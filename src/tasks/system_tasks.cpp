#include "system_tasks.h"
#include "task_config.h"
#include "../config/global_vars.h"
#include "../config/constants.h"
#include "config/pins.h"
#include "rtthread.h"
#include "drivers/pin.h"

// 按键检测任务
void key_detection(void *parameter)
{
    rt_kprintf("[Key] task started\n");
    
    while (1)
    {
        rt_thread_mdelay(20); 
    }
}

// 通知用户活动（用于唤醒屏幕）
void notify_user_activity(void)
{
    uint8_t signal = 1;
    rt_mq_send(activity_queue, &signal, sizeof(uint8_t));
}