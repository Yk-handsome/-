#include "global_vars.h"
// #include "lvgl.h"  // 已在头文件中包含

// ====== RT-Thread同步对象 ======
rt_mutex_t lvglMutex = RT_NULL;
rt_mutex_t I2CMutex2 = RT_NULL;  // I2C2 互斥锁 (QMC6309、BMI270、OPT3001)
rt_mutex_t I2CMutex3 = RT_NULL;  // I2C3 互斥锁 (MT3511、线性马达、电池电量检测)
rt_sem_t home_update_semaphore = RT_NULL;
// 注意：lcd_sema 由 SDK 的 lv_lcd_init() 自动创建，无需手动定义
// ====== 空闲检测相关 ======
rt_mq_t activity_queue = RT_NULL;
// ====== 硬件对象 ======
// QMC6309 compass;  // 需要 QMC6309 头文件
// ====== LVGL界面对象 ======
// ====== 系统标志 ======
uint8_t lvgl_encoder_key_flag = 0;
int8_t step = 0;
uint8_t warning_flag = 0; // 新增：警告标志
uint8_t back_key_flag = 0;
uint8_t back_double_click_flag = 0;
uint8_t lvgl_flag = 1;
uint8_t LED_flag = 0;
uint8_t encoderKeyFlag = 0;
uint8_t encoder_double_click_flag = 0;  // ENCODER双击标志
uint8_t encoderMediumPressFlag = 0;  // 新增：编码器中等长按标志（500ms）
uint8_t encoderLongPressFlag = 0;
uint8_t encoderPressedState = 0;  // 新增：编码器按键持续按下状态
int tab_index = 0;//tabview_bottom index
uint8_t mark_hidden_flag=1;
// ====== 编码器相关 ======
encoder_state_t encoder_state = {0};

// ====== 传感器数据 ======
float depth = 0.0f;
float temp = 25.0f;
float press = 1013.25f;
int compassReading = 0;

// ====== 时间相关 ======
uint32_t StartTime = 0;
char time_str[10] = "00:00:00";
// ====== 潜水状态相关 ======
bool is_diving_for_buhlmann = false;  // 是否在潜水中（用于Buhlmann算法计算）
// ====== lvgl相关 ======
lv_indev_t *encoder_indev;

// ====== 任务句柄（用于暂停/恢复）======
rt_thread_t lvglTaskHandle = RT_NULL;
rt_thread_t uiButtonHandlerTaskHandle = RT_NULL;
rt_thread_t homeUpdateTaskHandle = RT_NULL;
rt_thread_t ms5837TaskHandle = RT_NULL;
rt_thread_t mt3511TaskHandle = RT_NULL;
rt_thread_t bm1270TaskHandle = RT_NULL;
rt_thread_t ledTaskHandle = RT_NULL;
rt_thread_t keyDetectionTaskHandle = RT_NULL;
rt_thread_t qmc6309TaskHandle = RT_NULL;
rt_thread_t compassPosTaskHandle = RT_NULL;
rt_thread_t startTimeTaskHandle = RT_NULL;
rt_thread_t serialRxTaskHandle = RT_NULL;
rt_thread_t serialProcessTaskHandle = RT_NULL;
rt_thread_t idleTaskHandle = RT_NULL;
rt_thread_t buhlmannTaskHandle = RT_NULL;
rt_thread_t aw8692TaskHandle = RT_NULL;
rt_thread_t max17043TaskHandle = RT_NULL;
rt_thread_t opt3001TaskHandle = RT_NULL;

// ====== 电源管理相关 ======
uint8_t is_screen_off = 0;  // 屏幕是否熄灭
uint8_t enter_hibernate_flag = 0;  // 进入休眠模式标志（按键长按3秒）
rt_thread_t hibernateTaskHandle = RT_NULL;  // 休眠任务句柄
// ====== 按键检测相关 ======
uint8_t enable_double_click_detection = 0;  // 默认禁用双击检测（快速响应）

// ====== 调试功能相关 ======
int debug_time_acceleration = 1;  // 调试用时间倍速（默认1倍速）