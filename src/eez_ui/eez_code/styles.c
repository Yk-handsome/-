#include "styles.h"
#include "images.h"
#include "fonts.h"

#include "ui.h"
#include "screens.h"

//
// Style: menu_button_style
//

void init_style_menu_button_style_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_border_color(style, lv_color_hex(0xff00ff00));
    lv_style_set_border_width(style, 2);
    lv_style_set_text_color(style, lv_color_hex(0xff00ff00));
    lv_style_set_text_font(style, &ui_font_sfmid32);
    lv_style_set_radius(style, 14);
    lv_style_set_bg_color(style, lv_color_hex(0xff00ff00));
    lv_style_set_bg_opa(style, 0);
    lv_style_set_shadow_width(style, 0);
};

lv_style_t *get_style_menu_button_style_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_mem_alloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_menu_button_style_MAIN_DEFAULT(style);
    }
    return style;
};

void init_style_menu_button_style_MAIN_FOCUSED(lv_style_t *style) {
    lv_style_set_text_color(style, lv_color_hex(0xff000000));
    lv_style_set_text_font(style, &ui_font_sfmid32);
    lv_style_set_bg_opa(style, 255);
};

lv_style_t *get_style_menu_button_style_MAIN_FOCUSED() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_mem_alloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_menu_button_style_MAIN_FOCUSED(style);
    }
    return style;
};

void init_style_menu_button_style_MAIN_FOCUS_KEY(lv_style_t *style) {
    lv_style_set_outline_width(style, 0);
};

lv_style_t *get_style_menu_button_style_MAIN_FOCUS_KEY() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_mem_alloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_menu_button_style_MAIN_FOCUS_KEY(style);
    }
    return style;
};

void add_style_menu_button_style(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_menu_button_style_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(obj, get_style_menu_button_style_MAIN_FOCUSED(), LV_PART_MAIN | LV_STATE_FOCUSED);
    lv_obj_add_style(obj, get_style_menu_button_style_MAIN_FOCUS_KEY(), LV_PART_MAIN | LV_STATE_FOCUS_KEY);
};

void remove_style_menu_button_style(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_menu_button_style_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_remove_style(obj, get_style_menu_button_style_MAIN_FOCUSED(), LV_PART_MAIN | LV_STATE_FOCUSED);
    lv_obj_remove_style(obj, get_style_menu_button_style_MAIN_FOCUS_KEY(), LV_PART_MAIN | LV_STATE_FOCUS_KEY);
};

//
// Style: focused_button
//

void init_style_focused_button_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_bg_color(style, lv_color_hex(0xff00ff00));
    lv_style_set_text_color(style, lv_color_hex(0xff000000));
    lv_style_set_bg_opa(style, 255);
    lv_style_set_radius(style, 8);
};

lv_style_t *get_style_focused_button_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_mem_alloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_focused_button_MAIN_DEFAULT(style);
    }
    return style;
};

void add_style_focused_button(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_focused_button_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

void remove_style_focused_button(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_focused_button_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

//
// Style: bar_style
//

void init_style_bar_style_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_bg_color(style, lv_color_hex(0xff000000));
    lv_style_set_bg_opa(style, 255);
    lv_style_set_text_color(style, lv_color_hex(0xff00ff00));
    lv_style_set_text_font(style, &ui_font_sdmid15);
    lv_style_set_border_width(style, 2);
    lv_style_set_border_color(style, lv_color_hex(0xff00ff00));
};

lv_style_t *get_style_bar_style_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_mem_alloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_bar_style_MAIN_DEFAULT(style);
    }
    return style;
};

void init_style_bar_style_MAIN_FOCUSED(lv_style_t *style) {
    lv_style_set_bg_color(style, lv_color_hex(0xff00ff00));
};

lv_style_t *get_style_bar_style_MAIN_FOCUSED() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_mem_alloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_bar_style_MAIN_FOCUSED(style);
    }
    return style;
};

void add_style_bar_style(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_bar_style_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(obj, get_style_bar_style_MAIN_FOCUSED(), LV_PART_MAIN | LV_STATE_FOCUSED);
};

void remove_style_bar_style(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_bar_style_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_remove_style(obj, get_style_bar_style_MAIN_FOCUSED(), LV_PART_MAIN | LV_STATE_FOCUSED);
};

//
// Style: row_edit_button_style
//

void init_style_row_edit_button_style_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_border_color(style, lv_color_hex(0xff00ff00));
    lv_style_set_text_color(style, lv_color_hex(0xff00ff00));
    lv_style_set_text_font(style, &ui_font_sfmid30);
    lv_style_set_radius(style, 14);
    lv_style_set_bg_color(style, lv_color_hex(0xff00ff00));
    lv_style_set_bg_opa(style, 0);
    lv_style_set_shadow_width(style, 0);
};

lv_style_t *get_style_row_edit_button_style_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_mem_alloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_row_edit_button_style_MAIN_DEFAULT(style);
    }
    return style;
};

void init_style_row_edit_button_style_MAIN_FOCUSED(lv_style_t *style) {
    lv_style_set_text_color(style, lv_color_hex(0xff000000));
    lv_style_set_border_color(style, lv_color_hex(0xff00ff00));
    lv_style_set_border_width(style, 0);
    lv_style_set_bg_opa(style, 255);
    lv_style_set_text_font(style, &ui_font_sfmid30);
};

lv_style_t *get_style_row_edit_button_style_MAIN_FOCUSED() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_mem_alloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_row_edit_button_style_MAIN_FOCUSED(style);
    }
    return style;
};

void init_style_row_edit_button_style_MAIN_DISABLED(lv_style_t *style) {
    lv_style_set_text_font(style, &ui_font_sfmid30);
    lv_style_set_text_opa(style, 255);
};

lv_style_t *get_style_row_edit_button_style_MAIN_DISABLED() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_mem_alloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_row_edit_button_style_MAIN_DISABLED(style);
    }
    return style;
};

void add_style_row_edit_button_style(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_row_edit_button_style_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(obj, get_style_row_edit_button_style_MAIN_FOCUSED(), LV_PART_MAIN | LV_STATE_FOCUSED);
    lv_obj_add_style(obj, get_style_row_edit_button_style_MAIN_DISABLED(), LV_PART_MAIN | LV_STATE_DISABLED);
};

void remove_style_row_edit_button_style(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_row_edit_button_style_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_remove_style(obj, get_style_row_edit_button_style_MAIN_FOCUSED(), LV_PART_MAIN | LV_STATE_FOCUSED);
    lv_obj_remove_style(obj, get_style_row_edit_button_style_MAIN_DISABLED(), LV_PART_MAIN | LV_STATE_DISABLED);
};

//
// Style: bar_canel
//

void init_style_bar_canel_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_bg_color(style, lv_color_hex(0xff000000));
    lv_style_set_bg_opa(style, 255);
    lv_style_set_radius(style, 14);
    lv_style_set_border_width(style, 2);
    lv_style_set_border_color(style, lv_color_hex(0xff00ff00));
    lv_style_set_text_color(style, lv_color_hex(0xff00ff00));
};

lv_style_t *get_style_bar_canel_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_mem_alloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_bar_canel_MAIN_DEFAULT(style);
    }
    return style;
};

void init_style_bar_canel_MAIN_FOCUSED(lv_style_t *style) {
    lv_style_set_bg_color(style, lv_color_hex(0xff000000));
    lv_style_set_text_color(style, lv_color_hex(0xff00ff00));
    lv_style_set_text_font(style, &ui_font_sfmid15);
    lv_style_set_bg_opa(style, 255);
};

lv_style_t *get_style_bar_canel_MAIN_FOCUSED() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_mem_alloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_bar_canel_MAIN_FOCUSED(style);
    }
    return style;
};

void init_style_bar_canel_INDICATOR_DEFAULT(lv_style_t *style) {
    lv_style_set_bg_color(style, lv_color_hex(0xff00ff00));
    lv_style_set_radius(style, 0);
};

lv_style_t *get_style_bar_canel_INDICATOR_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_mem_alloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_bar_canel_INDICATOR_DEFAULT(style);
    }
    return style;
};

void add_style_bar_canel(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_bar_canel_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_style(obj, get_style_bar_canel_MAIN_FOCUSED(), LV_PART_MAIN | LV_STATE_FOCUSED);
    lv_obj_add_style(obj, get_style_bar_canel_INDICATOR_DEFAULT(), LV_PART_INDICATOR | LV_STATE_DEFAULT);
};

void remove_style_bar_canel(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_bar_canel_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_remove_style(obj, get_style_bar_canel_MAIN_FOCUSED(), LV_PART_MAIN | LV_STATE_FOCUSED);
    lv_obj_remove_style(obj, get_style_bar_canel_INDICATOR_DEFAULT(), LV_PART_INDICATOR | LV_STATE_DEFAULT);
};

//
// Style: cancel_button
//

void init_style_cancel_button_MAIN_FOCUSED(lv_style_t *style) {
    lv_style_set_text_color(style, lv_color_hex(0xff00ff00));
    lv_style_set_text_font(style, &ui_font_sfmid32);
    lv_style_set_bg_color(style, lv_color_hex(0xff000000));
    lv_style_set_shadow_width(style, 0);
};

lv_style_t *get_style_cancel_button_MAIN_FOCUSED() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_mem_alloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_cancel_button_MAIN_FOCUSED(style);
    }
    return style;
};

void init_style_cancel_button_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_bg_color(style, lv_color_hex(0xff000000));
    lv_style_set_text_color(style, lv_color_hex(0xff00ff00));
    lv_style_set_text_font(style, &ui_font_sfmid32);
};

lv_style_t *get_style_cancel_button_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_mem_alloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_cancel_button_MAIN_DEFAULT(style);
    }
    return style;
};

void add_style_cancel_button(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_cancel_button_MAIN_FOCUSED(), LV_PART_MAIN | LV_STATE_FOCUSED);
    lv_obj_add_style(obj, get_style_cancel_button_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

void remove_style_cancel_button(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_cancel_button_MAIN_FOCUSED(), LV_PART_MAIN | LV_STATE_FOCUSED);
    lv_obj_remove_style(obj, get_style_cancel_button_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

//
// Style: home_label_default
//

void init_style_home_label_default_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_text_color(style, lv_color_hex(0xff00ff00));
    lv_style_set_text_font(style, &ui_font_sfmid15);
};

lv_style_t *get_style_home_label_default_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_mem_alloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_home_label_default_MAIN_DEFAULT(style);
    }
    return style;
};

void add_style_home_label_default(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_home_label_default_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

void remove_style_home_label_default(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_home_label_default_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

//
// Style: home_label_light
//

void init_style_home_label_light_MAIN_DEFAULT(lv_style_t *style) {
    lv_style_set_text_color(style, lv_color_hex(0xff000000));
    lv_style_set_text_font(style, &ui_font_sfmid15);
};

lv_style_t *get_style_home_label_light_MAIN_DEFAULT() {
    static lv_style_t *style;
    if (!style) {
        style = (lv_style_t *)lv_mem_alloc(sizeof(lv_style_t));
        lv_style_init(style);
        init_style_home_label_light_MAIN_DEFAULT(style);
    }
    return style;
};

void add_style_home_label_light(lv_obj_t *obj) {
    (void)obj;
    lv_obj_add_style(obj, get_style_home_label_light_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

void remove_style_home_label_light(lv_obj_t *obj) {
    (void)obj;
    lv_obj_remove_style(obj, get_style_home_label_light_MAIN_DEFAULT(), LV_PART_MAIN | LV_STATE_DEFAULT);
};

//
//
//

void add_style(lv_obj_t *obj, int32_t styleIndex) {
    typedef void (*AddStyleFunc)(lv_obj_t *obj);
    static const AddStyleFunc add_style_funcs[] = {
        add_style_menu_button_style,
        add_style_focused_button,
        add_style_bar_style,
        add_style_row_edit_button_style,
        add_style_bar_canel,
        add_style_cancel_button,
        add_style_home_label_default,
        add_style_home_label_light,
    };
    add_style_funcs[styleIndex](obj);
}

void remove_style(lv_obj_t *obj, int32_t styleIndex) {
    typedef void (*RemoveStyleFunc)(lv_obj_t *obj);
    static const RemoveStyleFunc remove_style_funcs[] = {
        remove_style_menu_button_style,
        remove_style_focused_button,
        remove_style_bar_style,
        remove_style_row_edit_button_style,
        remove_style_bar_canel,
        remove_style_cancel_button,
        remove_style_home_label_default,
        remove_style_home_label_light,
    };
    remove_style_funcs[styleIndex](obj);
}