#include "EncoderProc.h"
#include "lvgl.h"
#include "../config/global_vars.h"  // 引用全局变量
#include "rtthread.h"
#include "math.h"
void encoder_init(encoder_state_t* state) 
{
    state->accumulator = 0;
    state->last_time = 0;
    state->step_count = 0;
    state->direction = 0;
}

int8_t process_encoder_value(encoder_state_t* state, int32_t new_value) 
{
    uint32_t current_time = rt_tick_get();
    state->step_count = 0;
    
    // 如果有新的位移
    if (new_value != 0) {
        // 确定方向
        if (abs(new_value) > DIRECTION_THRESHOLD) {
            state->direction = (new_value > 0) ? 1 : -1;
        }
        
        // 累加位移
        state->accumulator += new_value;
        state->last_time = current_time;
    }
    // 无新位移时检查是否需要重置累加器
    else if (current_time - state->last_time > ACCUMULATOR_RESET_TIME) {
        // if(state->accumulator!=0){
        //     rt_kprintf("accumulator:%d\r\n",state->accumulator);
        // }
        
        state->accumulator = 0;
        state->direction = 0;
    }
    
    // 根据累加值和方向生成步进
    if (abs(state->accumulator) >= ENCODER_THRESHOLD) {
        state->step_count = state->direction;
        state->accumulator = 0;  // 重置累加器

    }
    
    return state->step_count;
}