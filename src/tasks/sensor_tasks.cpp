#include "sensor_tasks.h"
#include "task_config.h"
#include "../config/global_vars.h"
#include "bf0_hal_i2c.h"
#include "../config/pins.h"
#include "../modules/EncoderProc.h"
#include "rtthread.h"

// MT3511 任务函数
void MT3511_Read_Task(void *pvParameters)
{
    // I2C3 互斥锁保护 (初始化 + 循环读取)
    rt_mutex_take(I2CMutex3, RT_WAITING_FOREVER);

    // 初始化 MT3511 编码器 (SDA=39, SCL=40)
    // rt_kprintf("正在初始化 MT3511 编码器...\n");
    int8_t retry_count = 3;
    while (retry_count > 0)
    {
        if (mt3511.init())
        {
            rt_kprintf("MT3511 初始化成功!\n");
            break;
        }
        retry_count--;
        if (retry_count > 0)
        {
            rt_kprintf("MT3511 初始化失败，%d 次重试...\n", 4 - retry_count);
            rt_thread_delay(100);
        }
    }

    if (retry_count == 0)
    {
        rt_kprintf("MT3511 初始化失败，任务退出!\n");
        rt_mutex_release(I2CMutex3);
        return;
    }

    rt_mutex_release(I2CMutex3);  // 初始化完成，释放互斥锁

    const rt_tick_t xDelay = rt_tick_from_millisecond(MT3511_TASK_DELAY_MS);
    mt3511.reset();
    mt3511.begin();

    while (1)
    {
        rt_mutex_take(I2CMutex3, RT_WAITING_FOREVER);

        mt3511.readDisplacement();  // 读取位移数据

        rt_mutex_release(I2CMutex3);

        // 处理编码器值
        step = process_encoder_value(&encoder_state, mt3511.getDeltaX());
        // rt_kprintf("[MT3511] Step:%d\n",step);

        // 如果编码器有旋转，通知用户活动（用于唤醒屏幕）
        if (step != 0)
        {
        }

        rt_thread_delay(xDelay);
    }
}
