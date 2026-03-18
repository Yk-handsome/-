#ifndef ENCODER_PROC_H
#define ENCODER_PROC_H

#include <stdint.h>

// 编码器状态结构体
typedef struct {
    int32_t accumulator;    // 累加器
    uint32_t last_time;     // 上次更新时间
    int8_t step_count;      // 离散步进计数
    int32_t direction;      // 旋转方向
} encoder_state_t;

// 编码器配置参数
#define ENCODER_THRESHOLD 62     // 降低触发阈值  23
#define DIRECTION_THRESHOLD 10   // 方向判定阈值
#define ACCUMULATOR_RESET_TIME 500 // 累加器重置时间(ms)

// 函数声明
void encoder_init(encoder_state_t* state);
int8_t process_encoder_value(encoder_state_t* state, int32_t new_value);

#endif