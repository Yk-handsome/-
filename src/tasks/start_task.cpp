#include "start_task.h"
#include "task_config.h"
#include "../config/global_vars.h"
#include "sensor_tasks.h"
#include "system_tasks.h"
#include "rtthread.h"
#include "eez_ui/eez_code/ui.h"

// forward declaration for optional debug task
void serial_debug_task(void *pvParameters);

// 外部声明的信号量已经在global_vars.h中定义

void init_semaphores(void)
{
    // SDK内部会调用: rt_sem_init(&lcd_sema, "lv_lcd", 1, RT_IPC_FLAG_FIFO)

    // 创建其他信号量
    home_update_semaphore = rt_sem_create("home_update", 0, RT_IPC_FLAG_FIFO);

    // 创建互斥锁
    lvglMutex = rt_mutex_create("lvgl", RT_IPC_FLAG_FIFO);
    I2CMutex2 = rt_mutex_create("i2c2", RT_IPC_FLAG_FIFO);  // I2C2 (QMC6309、BMI270、OPT3001)
    I2CMutex3 = rt_mutex_create("i2c3", RT_IPC_FLAG_FIFO);  // I2C3 (MT3511、线性马达、电池电量检测)


    // 释放互斥锁，使其可用
    rt_mutex_release(lvglMutex);
    rt_mutex_release(I2CMutex2);
    rt_mutex_release(I2CMutex3);

    // ====== 空闲检测相关 ======
    activity_queue = rt_mq_create("activity", sizeof(uint8_t), 10, RT_IPC_FLAG_FIFO);
}

void LvglTask(void *parameter);
void create_all_tasks(void)
{
    // 任务配置
    TaskConfig_t lvglTaskConfig = TASK_CONFIG_LVGL;
    TaskConfig_t homeUpdateTaskConfig = TASK_CONFIG_UPDATE_HOME_DATE;
    TaskConfig_t ms5837TaskConfig = TASK_CONFIG_MS5837;
    TaskConfig_t mt3511TaskConfig = TASK_CONFIG_MT3511_READ;
    TaskConfig_t ledTaskConfig = TASK_CONFIG_LED_BREATHING;
    TaskConfig_t keyTaskConfig = TASK_CONFIG_KEY_DETECTION;
    TaskConfig_t qmc6309TaskConfig = TASK_CONFIG_QMC6309;
    TaskConfig_t compassPosTaskConfig = TASK_CONFIG_UPDATE_COMPASS_POS;
    TaskConfig_t startTimeTaskConfig = TASK_CONFIG_START_TIME;
    TaskConfig_t uiButtonHandlerTaskConfig = TASK_CONFIG_UI_BUTTON_HANDLER;
    TaskConfig_t bm1270TaskConfig = TASK_CONFIG_BM1270;
    TaskConfig_t serialRxTaskConfig = TASK_CONFIG_SERIAL_RX;
    TaskConfig_t serialProcessTaskConfig = TASK_CONFIG_SERIAL_PROCESS;
    TaskConfig_t idleTaskConfig = TASK_CONFIG_IDLE;
    TaskConfig_t buhlmannTaskConfig = TASK_CONFIG_BUHLMANN;
    TaskConfig_t aw8692TaskConfig = TASK_CONFIG_AW8692;
    TaskConfig_t max17043TaskConfig = TASK_CONFIG_MAX17043;
    TaskConfig_t opt3001TaskConfig = TASK_CONFIG_OPT3001;

    // 创建LVGL任务
    CREATE_TASK_WITH_HANDLE(LvglTask, lvglTaskConfig, lvglTaskHandle);

    CREATE_TASK_WITH_HANDLE(key_detection, keyTaskConfig, keyDetectionTaskHandle);
    // 创建按键检测任务
    CREATE_TASK_WITH_HANDLE(ui_button_handler_task, uiButtonHandlerTaskConfig, uiButtonHandlerTaskHandle);
}


void start_task_init(void)
{
    // 初始化信号量
    init_semaphores();

    // 创建所有任务
    create_all_tasks();
}
#include "constants.h"
void LvglTask(void *parameter)
{
  while (1)
  {
    if (LVGL_LOCK() == RT_EOK)
    {
      ui_tick();
      lv_task_handler();
      LVGL_UNLOCK();
    }
    rt_thread_mdelay(LVGL_TASK_DELAY_MS); // 使用配置的延迟时间
  }
}
