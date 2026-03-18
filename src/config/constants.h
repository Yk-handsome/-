#ifndef CONSTANTS_H
#define CONSTANTS_H

// ====== LVGL相关常量 ======
#define LVGL_LOCK_TIMEOUT_MS 300 // LVGL互斥锁超时时间
#define tab_count 6              // 标签页数量

// ====== LVGL多线程保护宏定义 ======
#define LVGL_LOCK() rt_mutex_take(lvglMutex, LVGL_LOCK_TIMEOUT_MS)
#define LVGL_UNLOCK() rt_mutex_release(lvglMutex)

//组织氮气分压报警值
#define COMPARTMENT_ALERT 4000.0
//组织氮气分压最大值
#define COMPARTMENT_MAX 5000.0
#endif // CONSTANTS_H
