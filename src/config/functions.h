#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include "lvgl.h"

#ifdef __cplusplus
extern "C" {
#endif

// ====== 回调函数声明 ======
void lvgl_log_cb(const char *buf);
void encoder_read_cb(lv_indev_drv_t *drv, lv_indev_data_t *data);

#ifdef __cplusplus
}
#endif

#endif // FUNCTIONS_H
