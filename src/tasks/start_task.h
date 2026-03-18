#ifndef START_TASK_H
#define START_TASK_H

#ifdef __cplusplus
extern "C" {
#endif

#include "rtthread.h"
#include <rtdef.h>

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

// 函数声明
void init_semaphores(void);
void create_all_tasks(void);
void start_task_init(void);

#endif

#endif // START_TASK_H
