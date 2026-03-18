#ifndef EEZ_LVGL_UI_STYLES_H
#define EEZ_LVGL_UI_STYLES_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

// Style: menu_button_style
lv_style_t *get_style_menu_button_style_MAIN_DEFAULT();
lv_style_t *get_style_menu_button_style_MAIN_FOCUSED();
lv_style_t *get_style_menu_button_style_MAIN_FOCUS_KEY();
void add_style_menu_button_style(lv_obj_t *obj);
void remove_style_menu_button_style(lv_obj_t *obj);

// Style: focused_button
lv_style_t *get_style_focused_button_MAIN_DEFAULT();
void add_style_focused_button(lv_obj_t *obj);
void remove_style_focused_button(lv_obj_t *obj);

// Style: bar_style
lv_style_t *get_style_bar_style_MAIN_DEFAULT();
lv_style_t *get_style_bar_style_MAIN_FOCUSED();
void add_style_bar_style(lv_obj_t *obj);
void remove_style_bar_style(lv_obj_t *obj);

// Style: row_edit_button_style
lv_style_t *get_style_row_edit_button_style_MAIN_DEFAULT();
lv_style_t *get_style_row_edit_button_style_MAIN_FOCUSED();
lv_style_t *get_style_row_edit_button_style_MAIN_DISABLED();
void add_style_row_edit_button_style(lv_obj_t *obj);
void remove_style_row_edit_button_style(lv_obj_t *obj);

// Style: bar_canel
lv_style_t *get_style_bar_canel_MAIN_DEFAULT();
lv_style_t *get_style_bar_canel_MAIN_FOCUSED();
lv_style_t *get_style_bar_canel_INDICATOR_DEFAULT();
void add_style_bar_canel(lv_obj_t *obj);
void remove_style_bar_canel(lv_obj_t *obj);

// Style: cancel_button
lv_style_t *get_style_cancel_button_MAIN_FOCUSED();
lv_style_t *get_style_cancel_button_MAIN_DEFAULT();
void add_style_cancel_button(lv_obj_t *obj);
void remove_style_cancel_button(lv_obj_t *obj);

// Style: home_label_default
lv_style_t *get_style_home_label_default_MAIN_DEFAULT();
void add_style_home_label_default(lv_obj_t *obj);
void remove_style_home_label_default(lv_obj_t *obj);

// Style: home_label_light
lv_style_t *get_style_home_label_light_MAIN_DEFAULT();
void add_style_home_label_light(lv_obj_t *obj);
void remove_style_home_label_light(lv_obj_t *obj);

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_STYLES_H*/