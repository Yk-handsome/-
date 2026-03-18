#ifndef EEZ_LVGL_UI_EVENTS_H
#define EEZ_LVGL_UI_EVENTS_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct{
    uint8_t Storage_selected_row[6];// 每列选中行
    int32_t Storage_row[6]; // 五列的数据
    bool Storage_isEmpty; // 三行是否为空
}scr_state;

typedef struct{
    scr_state scr[4];//menu2的3个行存储值
} menu2_screen_t;

extern menu2_screen_t menu2_screen_data;

void init_menu2_tab_panel_name(void);
void init_menu2_cancel_bar_name(void);
void init_menu2_bar_name(void);
void init_home_tab_panel_name(void);

void home_switch_hide_param();//隐藏参数，设置label

void sync_menu3_edit_to_menu2_storage(void);
void menu2_switch_hide_param();
// 取消动画控制（对外接口，用于按键返回等操作）
void stop_menu3_cancel_timers(void);
void stop_menu2_cancel_timers(void);
void start_menu2_cancel_animation(void);

#define MENU2_PARAM_SURFGF    1
#define MENU2_PARAM_GAS       2
#define MENU2_PARAM_MAX_DEPTH 3
#define MENU2_PARAM_MOD       4
#define MENU2_PARAM_PPO2      5
#define MENU2_PARAM_CONSERV   6
#define MENU2_PARAM_COMPASS   7
#define MENU2_PARAM_T1        8
#define MENU2_PARAM_OTU       9
#define MENU2_PARAM_CNS       10
#define MENU2_PARAM_TTS       11
#define MENU2_PARAM_GF99      12

void menu_row_edit_build_positions_map(void);
void menu_row_edit_set_param_str(uint8_t Param_id, const char *s);
void menu_row_edit_set_param_int(uint8_t Param_id, int32_t v);
void menu_row_edit_set_param_float(uint8_t Param_id, float f);

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_EVENTS_H*/