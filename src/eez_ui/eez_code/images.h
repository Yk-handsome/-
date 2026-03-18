#ifndef EEZ_LVGL_UI_IMAGES_H
#define EEZ_LVGL_UI_IMAGES_H

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

extern const lv_img_dsc_t img_img_compass;
extern const lv_img_dsc_t img_jt;
extern const lv_img_dsc_t img_dview;
extern const lv_img_dsc_t img_dive_log;
extern const lv_img_dsc_t img_ndl_planner;
extern const lv_img_dsc_t img_divelog;
extern const lv_img_dsc_t img_setting;
extern const lv_img_dsc_t img_polar_radar;
extern const lv_img_dsc_t img_water_tank;
extern const lv_img_dsc_t img_buddy_track;
extern const lv_img_dsc_t img_bettery;
extern const lv_img_dsc_t img_led;
extern const lv_img_dsc_t img_sos;
extern const lv_img_dsc_t img_green_test_1;
extern const lv_img_dsc_t img_ai_marine;
extern const lv_img_dsc_t img_buddy_track_radar;
extern const lv_img_dsc_t img_map;
extern const lv_img_dsc_t img_dive3;
extern const lv_img_dsc_t img_dive6;
extern const lv_img_dsc_t img_speed0;
extern const lv_img_dsc_t img_float3;
extern const lv_img_dsc_t img_float6;
extern const lv_img_dsc_t img_hexagon_radar;
extern const lv_img_dsc_t img_151;
extern const lv_img_dsc_t img_mark;
extern const lv_img_dsc_t img_gradient;
extern const lv_img_dsc_t img_panel_img;
extern const lv_img_dsc_t img_right;
extern const lv_img_dsc_t img_left;
extern const lv_img_dsc_t img_sqare_ai;
extern const lv_img_dsc_t img_defend;
extern const lv_img_dsc_t img_warning;
extern const lv_img_dsc_t img_zhuzi;
extern const lv_img_dsc_t img_gyroscope;
extern const lv_img_dsc_t img_ndl_line;
extern const lv_img_dsc_t img_mod_arrow;
extern const lv_img_dsc_t img_s_mod_arrow;
extern const lv_img_dsc_t img_mod_change;
extern const lv_img_dsc_t img_light_battery;

#ifndef EXT_IMG_DESC_T
#define EXT_IMG_DESC_T
typedef struct _ext_img_desc_t {
    const char *name;
    const lv_img_dsc_t *img_dsc;
} ext_img_desc_t;
#endif

extern const ext_img_desc_t images[39];

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_IMAGES_H*/