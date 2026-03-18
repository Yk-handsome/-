#include "functions.h"
#include "global_vars.h"
#include "rtthread.h"

void lvgl_log_cb(const char *buf)
{
  rt_kprintf("%s", buf);
}

void encoder_read_cb(lv_indev_drv_t *drv, lv_indev_data_t *data)
{
  // 外部声明的变量
  extern int8_t step;
  extern uint8_t lvgl_encoder_key_flag;

  data->enc_diff = -step;
  step = 0;
  
  // 读取按键状态
  bool current_button_state = 0;
  // 状态机方案2
  if (lvgl_encoder_key_flag == 1)
  {
    current_button_state = lvgl_encoder_key_flag;
    lvgl_encoder_key_flag = 0;
  }
  data->state = current_button_state ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
}
