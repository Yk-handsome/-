#ifndef EEZ_LVGL_UI_VARS_H
#define EEZ_LVGL_UI_VARS_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// enum declarations

// Flow global variables

enum FlowGlobalVariables {
    FLOW_GLOBAL_VARIABLE_PPO2_DIVE_VAL = 0,
    FLOW_GLOBAL_VARIABLE_GAS_TYPE = 1,
    FLOW_GLOBAL_VARIABLE_SALINITY_TYPE = 2,
    FLOW_GLOBAL_VARIABLE_PPO2_INDEX = 3,
    FLOW_GLOBAL_VARIABLE_PPO2_NEW_INDEX = 4,
    FLOW_GLOBAL_VARIABLE_CONSERVATION_TYPE = 5,
    FLOW_GLOBAL_VARIABLE_SAFETY_STOP_TYPE = 6,
    FLOW_GLOBAL_VARIABLE_CONSERVATION_VALUE = 7,
    FLOW_GLOBAL_VARIABLE_VIBRATION_TYPE = 8,
    FLOW_GLOBAL_VARIABLE_ALERT_DEPTH = 9,
    FLOW_GLOBAL_VARIABLE_ALERT_TIME_VALUE = 10,
    FLOW_GLOBAL_VARIABLE_LED_COLOR_TYPE = 11,
    FLOW_GLOBAL_VARIABLE_GRADIEN_SLIDER = 12,
    FLOW_GLOBAL_VARIABLE_ROW_EDIT_1_1 = 13,
    FLOW_GLOBAL_VARIABLE_ROW_EDIT_1_2 = 14,
    FLOW_GLOBAL_VARIABLE_ROW_EDIT_1_3 = 15,
    FLOW_GLOBAL_VARIABLE_ROW_EDIT_1_4 = 16,
    FLOW_GLOBAL_VARIABLE_ROW_EDIT_1_5 = 17,
    FLOW_GLOBAL_VARIABLE_ROW_EDIT_2_1 = 18,
    FLOW_GLOBAL_VARIABLE_ROW_EDIT_2_2 = 19,
    FLOW_GLOBAL_VARIABLE_ROW_EDIT_2_3 = 20,
    FLOW_GLOBAL_VARIABLE_ROW_EDIT_2_4 = 21,
    FLOW_GLOBAL_VARIABLE_ROW_EDIT_2_5 = 22,
    FLOW_GLOBAL_VARIABLE_ROW_EDIT_3_1 = 23,
    FLOW_GLOBAL_VARIABLE_ROW_EDIT_3_2 = 24,
    FLOW_GLOBAL_VARIABLE_ROW_EDIT_3_3 = 25,
    FLOW_GLOBAL_VARIABLE_ROW_EDIT_3_4 = 26,
    FLOW_GLOBAL_VARIABLE_ROW_EDIT_3_5 = 27,
    FLOW_GLOBAL_VARIABLE_TEMP_GF_LOW = 28,
    FLOW_GLOBAL_VARIABLE_TEMP_GF_HIGH = 29,
    FLOW_GLOBAL_VARIABLE_NITROX_GAS_INDEX_TEMP = 30,
    FLOW_GLOBAL_VARIABLE_NITROX_GAS_INDEX = 31,
    FLOW_GLOBAL_VARIABLE_UINTS_DEPTH = 32
};

// Native global variables

extern int32_t get_var_variable1();
extern void set_var_variable1(int32_t value);
extern const char *get_var_dive_start_time();
extern void set_var_dive_start_time(const char *value);
extern int32_t get_var_ndl();
extern void set_var_ndl(int32_t value);
extern int32_t get_var_depth_integer_part();
extern void set_var_depth_integer_part(int32_t value);
extern int32_t get_var_depth_decimal_part();
extern void set_var_depth_decimal_part(int32_t value);
extern int32_t get_var_temperature();
extern void set_var_temperature(int32_t value);
extern int32_t get_var_battery();
extern void set_var_battery(int32_t value);
extern const char *get_var_max_depth();
extern void set_var_max_depth(const char *value);
extern const char *get_var_mod();
extern void set_var_mod(const char *value);
extern float get_var_ppo2();
extern void set_var_ppo2(float value);
extern const char *get_var_brightness_value();
extern void set_var_brightness_value(const char *value);
extern int32_t get_var_led_color();
extern void set_var_led_color(int32_t value);
extern const char *get_var_gas_type_global();
extern void set_var_gas_type_global(const char *value);
extern const char *get_var_conserv();
extern void set_var_conserv(const char *value);
extern const char *get_var_brightness_type();
extern void set_var_brightness_type(const char *value);
extern int32_t get_var_brathe_freq_value();
extern void set_var_brathe_freq_value(int32_t value);
extern int32_t get_var_max_brig_value();
extern void set_var_max_brig_value(int32_t value);
extern int32_t get_var_min_brig_value();
extern void set_var_min_brig_value(int32_t value);
extern int32_t get_var_led_start_flag();
extern void set_var_led_start_flag(int32_t value);
extern int32_t get_var_costom_color();
extern void set_var_costom_color(int32_t value);
extern int32_t get_var_direction();
extern void set_var_direction(int32_t value);
extern int32_t get_var_dirction_offset();
extern void set_var_dirction_offset(int32_t value);
extern int32_t get_var_screen_brightness_value();
extern void set_var_screen_brightness_value(int32_t value);
extern int32_t get_var_mark_direction();
extern void set_var_mark_direction(int32_t value);
extern int32_t get_var_direction_diff();
extern void set_var_direction_diff(int32_t value);
extern int32_t get_var_row_edit_list();
extern void set_var_row_edit_list(int32_t value);
extern int32_t get_var_raw_edit_num1();
extern void set_var_raw_edit_num1(int32_t value);
extern int32_t get_var_raw_edit_num2();
extern void set_var_raw_edit_num2(int32_t value);
extern int32_t get_var_raw_edit_num3();
extern void set_var_raw_edit_num3(int32_t value);
extern int32_t get_var_raw_edit_num4();
extern void set_var_raw_edit_num4(int32_t value);
extern int32_t get_var_raw_edit_num5();
extern void set_var_raw_edit_num5(int32_t value);
extern int32_t get_var_oxygen_toxicity_unit();
extern void set_var_oxygen_toxicity_unit(int32_t value);
extern const char *get_var_time_to_suface();
extern void set_var_time_to_suface(const char *value);
extern const char *get_var_gradient_factor_99();
extern void set_var_gradient_factor_99(const char *value);
extern const char *get_var_surface_gradient_factor();
extern void set_var_surface_gradient_factor(const char *value);
extern const char *get_var_central_system_toxicity();
extern void set_var_central_system_toxicity(const char *value);
extern const char *get_var_time_label_right();
extern void set_var_time_label_right(const char *value);
extern const char *get_var_time_label_left();
extern void set_var_time_label_left(const char *value);
extern const char *get_var_time_label_hour_or_day();
extern void set_var_time_label_hour_or_day(const char *value);
extern const char *get_var_time_label_minute_or_hour();
extern void set_var_time_label_minute_or_hour(const char *value);
extern const char *get_var_ai_scientfic_name();
extern void set_var_ai_scientfic_name(const char *value);
extern const char *get_var_ai_common_name();
extern void set_var_ai_common_name(const char *value);
extern const char *get_var_ai_family__ai_class();
extern void set_var_ai_family__ai_class(const char *value);
extern int32_t get_var_ai_status();
extern void set_var_ai_status(int32_t value);
extern int32_t get_var_ai_hazard();
extern void set_var_ai_hazard(int32_t value);
extern const char *get_var_ai_niche();
extern void set_var_ai_niche(const char *value);
extern const char *get_var_ai_life();
extern void set_var_ai_life(const char *value);
extern const char *get_var_ai_description();
extern void set_var_ai_description(const char *value);
extern const char *get_var_need_mod_up_meters();
extern void set_var_need_mod_up_meters(const char *value);
extern const char *get_var_max_history_depth();
extern void set_var_max_history_depth(const char *value);
extern const char *get_var_type_num();
extern void set_var_type_num(const char *value);
extern int32_t get_var_t1_();
extern void set_var_t1_(int32_t value);
extern int32_t get_var_conservation_gf_low();
extern void set_var_conservation_gf_low(int32_t value);
extern int32_t get_var_conservation_gf_high();
extern void set_var_conservation_gf_high(int32_t value);
extern const char *get_var_home_depth_unit();
extern void set_var_home_depth_unit(const char *value);

extern void set_var_row_edit_num(uint8_t index,int32_t value);

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_VARS_H*/