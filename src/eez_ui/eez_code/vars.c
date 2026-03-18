#include "vars.h"
#include <string.h>
int32_t variable1;

int32_t get_var_variable1() {
    return variable1;
}

void set_var_variable1(int32_t value) {
    variable1 = value;
}

char dive_start_time[10] = "35:53";

const char *get_var_dive_start_time() {
    return dive_start_time;
}

void set_var_dive_start_time(const char *value) {
    strncpy(dive_start_time, value, sizeof(dive_start_time) / sizeof(char));
    dive_start_time[sizeof(dive_start_time) / sizeof(char) - 1] = 0;
}

int32_t ndl=22;

int32_t get_var_ndl() {
    return ndl;
}

void set_var_ndl(int32_t value) {
    ndl = value;
}

int32_t depth_integer_part=14;

int32_t get_var_depth_integer_part() {
    return depth_integer_part;
}

void set_var_depth_integer_part(int32_t value) {
    depth_integer_part = value;
}

int32_t depth_decimal_part;

int32_t get_var_depth_decimal_part() {
    return depth_decimal_part;
}

void set_var_depth_decimal_part(int32_t value) {
    depth_decimal_part = value;
}

int32_t temperature=20;

int32_t get_var_temperature() {
    return temperature;
}

void set_var_temperature(int32_t value) {
    temperature = value;
}

int32_t battery=26;

int32_t get_var_battery() {
    return battery;
}

void set_var_battery(int32_t value) {
    battery = value;
}
char max_depth[5] = "0m";

const char *get_var_max_depth() {
    return max_depth;
}

void set_var_max_depth(const char *value) {
    strncpy(max_depth, value, sizeof(max_depth) / sizeof(char));
    max_depth[sizeof(max_depth) / sizeof(char) - 1] = 0;
}

char max_history_depth[5] = "21m";

const char *get_var_max_history_depth() {
    return max_history_depth;
}

void set_var_max_history_depth(const char *value) {
    strncpy(max_history_depth, value, sizeof(max_history_depth) / sizeof(char));
    max_history_depth[sizeof(max_history_depth) / sizeof(char) - 1] = 0;
}

char gas_type_global[8] = "Air";

const char *get_var_gas_type_global() {
    return gas_type_global;
}

void set_var_gas_type_global(const char *value) {
    strncpy(gas_type_global, value, sizeof(gas_type_global) / sizeof(char));
    gas_type_global[sizeof(gas_type_global) / sizeof(char) - 1] = 0;
}

char mod[5] = "57m";

const char *get_var_mod() {
    return mod;
}

void set_var_mod(const char *value) {
    strncpy(mod, value, sizeof(mod) / sizeof(char));
    mod[sizeof(mod) / sizeof(char) - 1] = 0;
}
float ppo2 = 0;

float get_var_ppo2() {
    return ppo2;
}

void set_var_ppo2(float value) {
    ppo2 = value;
}

char type_num[4] = "T1";

const char *get_var_type_num() {
    return type_num;
}

void set_var_type_num(const char *value) {
    strncpy(type_num, value, sizeof(type_num) / sizeof(char));
    type_num[sizeof(type_num) / sizeof(char) - 1] = 0;
}

int32_t t1_ = 125;

int32_t get_var_t1_() {
    return t1_;
}

void set_var_t1_(int32_t value) {
    t1_ = value;
}


char conserv[10] = "40/85";

const char *get_var_conserv() {
    return conserv;
}

void set_var_conserv(const char *value) {
    strncpy(conserv, value, sizeof(conserv) / sizeof(char));
    conserv[sizeof(conserv) / sizeof(char) - 1] = 0;
}

char brigghtness_value[10] = "Auto";

const char *get_var_brigghtness_value() {
    return brigghtness_value;
}

void set_var_brigghtness_value(const char *value) {
    strncpy(brigghtness_value, value, sizeof(brigghtness_value) / sizeof(char));
    brigghtness_value[sizeof(brigghtness_value) / sizeof(char) - 1] = 0;
}

int32_t led_color=0x0000FF;

int32_t get_var_led_color() {
    return led_color;
}

void set_var_led_color(int32_t value) {
    led_color = value;
}
char brightness_value[10] = { 0 };

const char *get_var_brightness_value() {
    return brightness_value;
}

void set_var_brightness_value(const char *value) {
    strncpy(brightness_value, value, sizeof(brightness_value) / sizeof(char));
    brightness_value[sizeof(brightness_value) / sizeof(char) - 1] = 0;
}

char brightness_type[10] = { 0 };

const char *get_var_brightness_type() {
    return brightness_type;
}

void set_var_brightness_type(const char *value) {
    strncpy(brightness_type, value, sizeof(brightness_type) / sizeof(char));
    brightness_type[sizeof(brightness_type) / sizeof(char) - 1] = 0;
}
int32_t brathe_freq_value=2;

int32_t get_var_brathe_freq_value() {
    return brathe_freq_value;
}

void set_var_brathe_freq_value(int32_t value) {
    brathe_freq_value = value;
}
int32_t led_start_flag=0;

int32_t get_var_led_start_flag() {
    return led_start_flag;
}

void set_var_led_start_flag(int32_t value) {
    led_start_flag = value;
}
int32_t max_brig_value=255;

int32_t get_var_max_brig_value() {
    return max_brig_value;
}

void set_var_max_brig_value(int32_t value) {
    max_brig_value = value;
}
int32_t min_brig_value=0;

int32_t get_var_min_brig_value() {
    return min_brig_value;
}

void set_var_min_brig_value(int32_t value) {
    min_brig_value = value;
}

int32_t costom_color;

int32_t get_var_costom_color() {
    return costom_color;
}

void set_var_costom_color(int32_t value) {
    costom_color = value;
}
int32_t direction;

int32_t get_var_direction() {
    return direction;
}

void set_var_direction(int32_t value) {
    direction = value;
}
int32_t dirction_offset;

int32_t get_var_dirction_offset() {
    return dirction_offset;
}

void set_var_dirction_offset(int32_t value) {
    dirction_offset = value;
}
int32_t screen_brightness_value=7;

int32_t get_var_screen_brightness_value() {
    return screen_brightness_value;
}

void set_var_screen_brightness_value(int32_t value) {
    screen_brightness_value = value;
}
int32_t mark_direction;

int32_t get_var_mark_direction() {
    return mark_direction;
}

void set_var_mark_direction(int32_t value) {
    mark_direction = value;
}
int32_t direction_diff;

int32_t get_var_direction_diff() {
    return direction_diff;
}

void set_var_direction_diff(int32_t value) {
    direction_diff = value;
}



int32_t oxygen_toxicity_unit = 0;

int32_t get_var_oxygen_toxicity_unit() {
    return oxygen_toxicity_unit;
}

void set_var_oxygen_toxicity_unit(int32_t value) {
    oxygen_toxicity_unit = value;
}

char time_to_suface[6] = "0:00";

const char *get_var_time_to_suface() {
    return time_to_suface;
}

void set_var_time_to_suface(const char *value) {
    strncpy(time_to_suface, value, sizeof(time_to_suface) / sizeof(char));
    time_to_suface[sizeof(time_to_suface) / sizeof(char) - 1] = 0;
}

char gradient_factor_99[10] = { 0 };

const char *get_var_gradient_factor_99() {
    return gradient_factor_99;
}

void set_var_gradient_factor_99(const char *value) {
    strncpy(gradient_factor_99, value, sizeof(gradient_factor_99) / sizeof(char));
    gradient_factor_99[sizeof(gradient_factor_99) / sizeof(char) - 1] = 0;
}

char central_system_toxicity[10] = { 0 };

const char *get_var_central_system_toxicity() {
    return central_system_toxicity;
}

void set_var_central_system_toxicity(const char *value) {
    strncpy(central_system_toxicity, value, sizeof(central_system_toxicity) / sizeof(char));
    central_system_toxicity[sizeof(central_system_toxicity) / sizeof(char) - 1] = 0;
}

char surface_gradient_factor[6] = { 0 };

const char *get_var_surface_gradient_factor() {
    return surface_gradient_factor;
}

void set_var_surface_gradient_factor(const char *value) {
    strncpy(surface_gradient_factor, value, sizeof(surface_gradient_factor) / sizeof(char));
    surface_gradient_factor[sizeof(surface_gradient_factor) / sizeof(char) - 1] = 0;
}


/*menu_row_edit保存状态*/

int32_t row_edit_list;

int32_t raw_edit_num1= 0;
int32_t raw_edit_num2= 0;
int32_t raw_edit_num3= 0;
int32_t raw_edit_num4= 0;
int32_t raw_edit_num5= 0;

int32_t get_var_raw_edit_num1() {
    return raw_edit_num1;
}

void set_var_raw_edit_num1(int32_t value) {
    raw_edit_num1 = value;
}

int32_t get_var_raw_edit_num2() {
    return raw_edit_num2;
}

void set_var_raw_edit_num2(int32_t value) {
    raw_edit_num2 = value;
}

int32_t get_var_raw_edit_num3() {
    return raw_edit_num3;
}

void set_var_raw_edit_num3(int32_t value) {
    raw_edit_num3 = value;
}

int32_t get_var_raw_edit_num4() {
    return raw_edit_num4;
}

void set_var_raw_edit_num4(int32_t value) {
    raw_edit_num4 = value;
}

int32_t get_var_raw_edit_num5() {
    return raw_edit_num5;
}

void set_var_raw_edit_num5(int32_t value) {
    raw_edit_num5 = value;
}

int32_t get_var_row_edit_list() {
    return row_edit_list;
}

void set_var_row_edit_list(int32_t value) {
    row_edit_list = value;
}

void set_var_row_edit_num(uint8_t index,int32_t value)
{
    switch(index)
    {
        case 1:
            raw_edit_num1 = value;
            break;
        case 2:
            raw_edit_num2 = value;
            break;
        case 3:
            raw_edit_num3 = value;
            break;
        case 4:
            raw_edit_num4 = value;
            break;
        case 5:
            raw_edit_num5 = value;
            break;
        default:
            break;
    }
}


/*home_time*/

char time_label_right[5] = "59";

const char *get_var_time_label_right() {
    return time_label_right;
}

void set_var_time_label_right(const char *value) {
    strncpy(time_label_right, value, sizeof(time_label_right) / sizeof(char));
    time_label_right[sizeof(time_label_right) / sizeof(char) - 1] = 0;
}
char time_label_left[5] = "23";

const char *get_var_time_label_left() {
    return time_label_left;
}

void set_var_time_label_left(const char *value) {
    strncpy(time_label_left, value, sizeof(time_label_left) / sizeof(char));
    time_label_left[sizeof(time_label_left) / sizeof(char) - 1] = 0;
}



char time_label_hour_or_day[10] = "h";

const char *get_var_time_label_hour_or_day() {
    return time_label_hour_or_day;
}

void set_var_time_label_hour_or_day(const char *value) {
    strncpy(time_label_hour_or_day, value, sizeof(time_label_hour_or_day) / sizeof(char));
    time_label_hour_or_day[sizeof(time_label_hour_or_day) / sizeof(char) - 1] = 0;
}

char time_label_minute_or_hour[10] = "m";

const char *get_var_time_label_minute_or_hour() {
    return time_label_minute_or_hour;
}

void set_var_time_label_minute_or_hour(const char *value) {
    strncpy(time_label_minute_or_hour, value, sizeof(time_label_minute_or_hour) / sizeof(char));
    time_label_minute_or_hour[sizeof(time_label_minute_or_hour) / sizeof(char) - 1] = 0;
}

/*------------------------------AI识别---------------------------------*/
// 学名：32字节（双名法/三名法足够）
char ai_scientfic_name[32] = "Platax teira";
const char *get_var_ai_scientfic_name() {
    return ai_scientfic_name;
}
void set_var_ai_scientfic_name(const char *value) {
    strncpy(ai_scientfic_name, value, sizeof(ai_scientfic_name));
    ai_scientfic_name[sizeof(ai_scientfic_name) - 1] = 0; // 简化：sizeof(char)=1，可省略
}

// 通用名：64字节（覆盖所有鱼类通用名）
char ai_common_name[64] = "Thicklip cichlid";
const char *get_var_ai_common_name() {
    return ai_common_name;
}
void set_var_ai_common_name(const char *value) {
    strncpy(ai_common_name, value, sizeof(ai_common_name));
    ai_common_name[sizeof(ai_common_name) - 1] = 0;
}

// 纲+科：48字节（组合名足够）
char ai_family__ai_class[48] = "Actinopterygii Cichlidae";
const char *get_var_ai_family__ai_class() {
    return ai_family__ai_class;
}
void set_var_ai_family__ai_class(const char *value) {
    strncpy(ai_family__ai_class, value, sizeof(ai_family__ai_class));
    ai_family__ai_class[sizeof(ai_family__ai_class) - 1] = 0;
}


int32_t ai_status = 1;
int32_t get_var_ai_status() { return ai_status; }
void set_var_ai_status(int32_t value) { ai_status = value; }

int32_t ai_hazard = 2;
int32_t get_var_ai_hazard() { return ai_hazard; }
void set_var_ai_hazard(int32_t value) { ai_hazard = value; }

// 生态位：64字节
char ai_niche[64] = "Carnivore";
const char *get_var_ai_niche() { return ai_niche; }
void set_var_ai_niche(const char *value) {
    strncpy(ai_niche, value, sizeof(ai_niche));
    ai_niche[sizeof(ai_niche) - 1] = 0;
}

// 生命周期：64字节
char ai_life[64] = "2-18 years";
const char *get_var_ai_life() { return ai_life; }
void set_var_ai_life(const char *value) {
    strncpy(ai_life, value, sizeof(ai_life));
    ai_life[sizeof(ai_life) - 1] = 0;
}

char ai_description[100] ="This is a colorful, curious fish with distinctive thick lips!";
const char *get_var_ai_description() { return ai_description; }
void set_var_ai_description(const char *value) {
    strncpy(ai_description, value, sizeof(ai_description));
    ai_description[sizeof(ai_description) - 1] = 0;
}

char need_mod_up_meters[5] = "12m";

const char *get_var_need_mod_up_meters() {
    return need_mod_up_meters;
}

void set_var_need_mod_up_meters(const char *value) {
    strncpy(need_mod_up_meters, value, sizeof(need_mod_up_meters) / sizeof(char));
    need_mod_up_meters[sizeof(need_mod_up_meters) / sizeof(char) - 1] = 0;
}

int32_t conservation_gf_low = 40;

int32_t get_var_conservation_gf_low() {
    return conservation_gf_low;
}

void set_var_conservation_gf_low(int32_t value) {
    conservation_gf_low = value;
}

int32_t conservation_gf_high = 85;

int32_t get_var_conservation_gf_high() {
    return conservation_gf_high;
}

void set_var_conservation_gf_high(int32_t value) {
    conservation_gf_high = value;
}

char home_depth_unit[4] = "m";

const char *get_var_home_depth_unit() {
    return home_depth_unit;
}

void set_var_home_depth_unit(const char *value) {
    strncpy(home_depth_unit, value, sizeof(home_depth_unit) / sizeof(char));
    home_depth_unit[sizeof(home_depth_unit) / sizeof(char) - 1] = 0;
}
