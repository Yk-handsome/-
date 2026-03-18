/**
 * @file mem_debug.h
 * @brief 内存调试辅助模块
 * @details 提供内存使用情况监控功能，帮助排查内存泄漏问题
 */
#ifndef MEM_DEBUG_H
#define MEM_DEBUG_H

#include <rtthread.h>

/**
 * @brief 打印当前系统内存状态
 */
void mem_debug_print(void);

/**
 * @brief 打印当前内存状态并附带标签
 * @param tag 标签字符串，用于标识打印位置
 */
void mem_debug_print_tag(const char* tag);

/**
 * @brief 获取当前可用内存（字节）
 * @return 可用内存大小
 */
rt_size_t mem_debug_get_free(void);

#endif // MEM_DEBUG_H
