/**
 * @file mem_debug.cpp
 * @brief 内存调试辅助模块实现
 */
#include "mem_debug.h"
#include <rtthread.h>

// 默认内存警告阈值 50KB
#ifndef MEM_WARN_THRESHOLD
#define MEM_WARN_THRESHOLD    (50 * 1024)
#endif

// 启用详细调试日志
#ifndef MEM_DEBUG_VERBOSE
#define MEM_DEBUG_VERBOSE     1
#endif

void mem_debug_print(void)
{
    rt_uint32_t total, used, max_used;
    rt_memory_info(&total, &used, &max_used);

    rt_kprintf("[MEM] Total:%u KB, Used:%u KB, MaxUsed:%u KB, Free:%u KB\n",
               total / 1024, used / 1024, max_used / 1024, (total - used) / 1024);

    // 内存不足时使用 LOG_E 级别打印警告
    if ((total - used) < MEM_WARN_THRESHOLD) {
        rt_kprintf("[ERR][MEM] 内存不足! 剩余:%u KB (阈值:%u KB)\n",
                   (total - used) / 1024, MEM_WARN_THRESHOLD / 1024);

#if MEM_DEBUG_VERBOSE
        // 打印更多信息帮助定位
        rt_kprintf("[MEM] 警告: 请检查动画/对象是否正确释放!\n");
#endif
    }
}

void mem_debug_print_tag(const char* tag)
{
    rt_uint32_t total, used, max_used;
    rt_memory_info(&total, &used, &max_used);

    rt_kprintf("[MEM][%s] Free:%u KB, Used:%u KB, MaxUsed:%u KB\n",
               tag, (total - used) / 1024, used / 1024, max_used / 1024);

#if MEM_DEBUG_VERBOSE
    // 每次带标签打印时也检查内存是否过低
    if ((total - used) < MEM_WARN_THRESHOLD) {
        rt_kprintf("[ERR][MEM][%s] 内存不足警告! 剩余:%u KB\n",
                   tag, (total - used) / 1024);
    }
#endif
}

rt_size_t mem_debug_get_free(void)
{
    rt_uint32_t total, used, max_used;
    rt_memory_info(&total, &used, &max_used);
    return total - used;
}
