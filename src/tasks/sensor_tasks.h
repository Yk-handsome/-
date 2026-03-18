#ifndef SENSOR_TASKS_H
#define SENSOR_TASKS_H

#ifdef __cplusplus
extern "C" {
#endif

#include "rtthread.h"

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#include "MT3511.h"

// 外部声明的互斥锁和传感器对象
extern rt_mutex_t I2CMutex3;  // I2C3 互斥锁 (MT3511、线性马达、电池电量检测)
extern int8_t step;
#endif

#ifdef __cplusplus
extern "C" {
#endif

// 传感器任务函数声明
void MT3511_Read_Task(void *pvParameters);

#ifdef __cplusplus
}
#endif

#endif // SENSOR_TASKS_H
