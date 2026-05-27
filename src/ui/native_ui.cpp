#include "native_ui.h"

#include "lvgl.h"
#include "rtthread.h"

extern "C" {
LV_IMG_DECLARE(F58);
LV_IMG_DECLARE(F59);
LV_IMG_DECLARE(F60);
LV_IMG_DECLARE(F61);
LV_IMG_DECLARE(F62);
LV_IMG_DECLARE(F63);
LV_IMG_DECLARE(F64);
LV_IMG_DECLARE(F65);
LV_IMG_DECLARE(F66);
LV_IMG_DECLARE(F67);
}

static lv_obj_t *g_main_image = NULL;

static const lv_img_dsc_t *g_images[] = {
    &F58,
    &F59,
    &F60,
    &F61,
    &F62,
    &F63,
    &F64,
    &F65,
    &F66,
    &F67,
};

static uint8_t g_image_index = 1; // Start with F59.

void native_ui_init(void)
{
    lv_obj_t *screen = lv_scr_act();
    lv_obj_set_style_bg_color(screen, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);

    g_main_image = lv_img_create(screen);
    lv_img_set_src(g_main_image, g_images[g_image_index]);
    lv_obj_center(g_main_image);
}

void native_ui_next_image(void)
{
    if (g_main_image == NULL)
    {
        native_ui_init();
        return;
    }

    g_image_index++;
    if (g_image_index >= (sizeof(g_images) / sizeof(g_images[0])))
    {
        g_image_index = 0;
    }

    lv_img_set_src(g_main_image, g_images[g_image_index]);
    lv_obj_center(g_main_image);
}
