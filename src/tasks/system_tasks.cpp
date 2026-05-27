#include "system_tasks.h"
#include "task_config.h"
#include "../config/global_vars.h"
#include "../config/constants.h"
#include "config/pins.h"
#include "rtthread.h"
#include "drivers/pin.h"
#include "../eez_ui/eez_code/images.h"
#include "../eez_ui/eez_code/screens.h"

static const lv_img_dsc_t *g_back_key_images[] = {
    &img_58,
    &img_59,
    &img_60,
    &img_61,
    &img_62,
    &img_63,
    &img_64,
    &img_65,
    &img_66,
    &img_67,
};

static uint8_t g_back_key_image_index = 1; // create_screen_qqq() starts with img_59

// 按键检测任务
// 外部声明的全局变量
void key_detection(void *parameter)
{
    // ENCODER 状态变量
    uint8_t enc_current_state = 0, enc_last_state = 0;
    u32 enc_press_time = 0, enc_release_time = 0;
    uint8_t enc_click_count = 0;
    uint8_t enc_medium_triggered = 0, enc_long_triggered = 0;

    // BACK 状态变量
    uint8_t back_current_state = 0, back_last_state = 0;
    u32 back_press_time = 0, back_release_time = 0;
    uint8_t back_click_count = 0;
    uint8_t back_long_triggered = 0;

    rt_kprintf("[Key] task started\n");

    while (1)
    {
        u32 current_tick = rt_tick_get();

        /* =========================================================
           1. ENCODER KEY 处理逻辑
           ========================================================= */
        enc_current_state = rt_pin_read(ENCODER_PIN);

        // 1.1 边沿检测：按下 (0 -> 1)
        if (enc_last_state == 0 && enc_current_state == 1)
        {
            enc_press_time = current_tick;
            enc_medium_triggered = 0; // 重置多阶长按锁
            enc_long_triggered = 0;
            // rt_kprintf("ENCODER Pressed\n"); // 屏蔽按下瞬间打印，避免与后续事件重叠导致日志冗余
        }

        // 1.2 状态维持：处理中长按与长按 (互斥触发)
        if (enc_current_state == 1)
        {
            u32 press_duration = current_tick - enc_press_time;

            // 长按判定 (1200ms)
            if (press_duration >= ENCODER_LONG_PRESS_TIMEOUT_MS && !enc_long_triggered)
            {
                encoderLongPressFlag = 1;
                enc_long_triggered = 1; // 锁定，防止重复触发
                rt_kprintf("ENCODER Long Press Detected (%d ms)\n", press_duration);
            }
            // 中长按判定 (500ms) - 只有在未触发长按的情况下才会触发
            else if (press_duration >= ENCODER_MEDIUM_PRESS_TIMEOUT_MS && !enc_medium_triggered && !enc_long_triggered)
            {
                encoderMediumPressFlag = 1;
                enc_medium_triggered = 1;
                rt_kprintf("ENCODER Medium Press Detected (%d ms)\n", press_duration);
            }
        }

        // 1.3 边沿检测：释放 (1 -> 0)
        if (enc_last_state == 1 && enc_current_state == 0)
        {
            u32 press_duration = current_tick - enc_press_time;

            // 仅当未触发任何长按，且持续时间大于20ms(隐式防抖)，才视作点击
            if (press_duration > 20 && !enc_medium_triggered && !enc_long_triggered)
            {
                if (enable_double_click_detection)
                {
                    enc_click_count++;
                    enc_release_time = current_tick; // 记录释放时刻，用于超时计算
                }
                else
                {
                    encoderKeyFlag = 1; // 未开启双击检测，触发零延迟单击响应
                    rt_kprintf("ENCODER Clicked (Fast Response, Duration: %d ms)\n", press_duration);
                }
            }
        }

        // 1.4 双击超时状态机 (非阻塞)
        if (enable_double_click_detection && enc_click_count > 0 && enc_current_state == 0)
        {
            if ((current_tick - enc_release_time) > ENCODER_DOUBLE_CLICK_TIMEOUT_MS)
            {
                if (enc_click_count == 1)
                {
                    encoderKeyFlag = 1; // 超时未发生第二次点击，确认为延迟单击
                    rt_kprintf("ENCODER Clicked (Delayed)\n");
                }
                else if (enc_click_count >= 2)
                {
                    encoder_double_click_flag = 1; // 确认为双击
                    rt_kprintf("ENCODER Double Click Detected\n");
                }
                enc_click_count = 0; // 结算完毕，清零计数器
            }
        }

        enc_last_state = enc_current_state;

        /* =========================================================
           2. BACK KEY 处理逻辑
           ========================================================= */
        back_current_state = rt_pin_read(BACK_PIN);

        // 2.1 边沿检测：按下
        if (back_last_state == 0 && back_current_state == 1)
        {
            back_press_time = current_tick;
            back_long_triggered = 0;
        }

        // 2.2 状态维持：处理长按关机/休眠
        if (back_current_state == 1)
        {
            u32 press_duration = current_tick - back_press_time;
            if (press_duration >= KEY_POWER_OFF_TIMEOUT_MS && !back_long_triggered)
            {
                enter_hibernate_flag = 1;
                back_long_triggered = 1;
                rt_kprintf("BACK Long Press Detected (Hibernate Triggered)\n");
            }
        }

        // 2.3 边沿检测：释放
        if (back_last_state == 1 && back_current_state == 0)
        {
            u32 press_duration = current_tick - back_press_time;

            if (press_duration > 20 && !back_long_triggered)
            {
                if (enable_double_click_detection)
                {
                    back_click_count++;
                    back_release_time = current_tick;
                }
                else
                {
                    back_key_flag = 1;
                    rt_kprintf("BACK Clicked (Fast Response, Duration: %d ms)\n", press_duration);
                }
            }
        }

        // 2.4 双击超时状态机 (非阻塞)
        if (enable_double_click_detection && back_click_count > 0 && back_current_state == 0)
        {
            if ((current_tick - back_release_time) > BACK_DOUBLE_CLICK_TIMEOUT_MS)
            {
                if (back_click_count == 1)
                {
                    back_key_flag = 1;
                    rt_kprintf("BACK Clicked [特殊界面]\n");
                }
                else if (back_click_count >= 2)
                {
                    back_double_click_flag = 1;
                    rt_kprintf("BACK Double Click Detected\n");
                }
                back_click_count = 0;
            }
        }

        back_last_state = back_current_state;

        rt_thread_mdelay(20); 
    }
}

// 通知用户活动（用于唤醒屏幕）
void notify_user_activity(void)
{
    uint8_t signal = 1;
    rt_mq_send(activity_queue, &signal, sizeof(uint8_t));
}


static void handle_back_key(void)
{
  back_key_flag = 0;

  lv_obj_t *image_obj = lv_obj_get_child(objects.qqq, 0);
  if (image_obj == NULL)
  {
    rt_kprintf("BACK image switch failed: image object not found\n");
    return;
  }

  g_back_key_image_index++;
  if (g_back_key_image_index >= (sizeof(g_back_key_images) / sizeof(g_back_key_images[0])))
  {
    g_back_key_image_index = 0;
  }

  lv_img_set_src(image_obj, g_back_key_images[g_back_key_image_index]);
}

void ui_button_handler_task(void *parameter)
{
  while (1)
  {
    // 检测休眠标志
    if(enter_hibernate_flag == 1)
    {
      enter_hibernate_flag = 0;  // 清除标志
      rt_kprintf("进入[休眠]模式...\n");
      rt_thread_mdelay(20);
      enter_hibernate_mode();  
    }


    // 获取LVGL互斥锁来保护UI操作
    if (LVGL_LOCK() == RT_EOK)
    {
      // 处理返回键
      if (back_key_flag == 1)
      {
        // notify_user_activity();  // 唤醒屏幕
        handle_back_key();
      }

      // 处理返回键双击
      if (back_double_click_flag == 1)
      {
        // notify_user_activity();  // 唤醒屏幕
        back_double_click_flag = 0;
      }

      // 处理encoder短按
      if (encoderKeyFlag == 1)
      {
        // notify_user_activity();  // 唤醒屏幕
        encoderKeyFlag = 0;
      }

      // 处理encoder中等长按（500ms）
      if (encoderMediumPressFlag == 1)
      {
        // notify_user_activity();  // 唤醒屏幕
        encoderMediumPressFlag = 0;
        // rt_kprintf("ENCODER Medium Press Detected\n");
      }

      // 处理encoder长按（1200ms）
      if (encoderLongPressFlag == 1)
      {
        // notify_user_activity();  // 唤醒屏幕
        encoderLongPressFlag = 0;
      }

      // 处理encoder双击
      if(encoder_double_click_flag==1)
      {
        // notify_user_activity();  // 唤醒屏幕
        encoder_double_click_flag = 0;
        // rt_kprintf("BACK Double Click Detected\n");
      }
      
      // 释放LVGL互斥锁
      LVGL_UNLOCK();
    }
    rt_thread_mdelay(UI_BUTTON_HANDLER_TASK_DELAY_MS);
  }
}
