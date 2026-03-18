# LVGL TTF 字体渲染移植指南

> **使用场景**: 在嵌入式设备上使用 TTF 矢量字体渲染中文、英文等 Unicode 字符
> 
> **特点**: 运行时动态渲染任意大小的字符，支持完整 Unicode

---

## 移植前必读

### 这个方案与普通 LVGL 字体的区别

| 特性 | 普通位图字体 | 本方案 TTF 字体 |
|------|-------------|----------------|
| 字体大小 | 固定（编译时确定） | 任意（运行时指定） |
| Unicode 支持 | 有限（需预编译所有字符） | 完整支持 |
| 内存占用 | 固定（大数组） | 动态（LRU 缓存） |
| 文件大小 | 大（每个字符一个位图） | 小（单一 TTF 文件） |

### 核心依赖

本方案需要以下 SDK 组件（SiFli SDK 自带）：

| 文件 | 功能 |
|------|------|
| `littlevgl2rtt.c` | LVGL 与 LCD 驱动初始化 |
| `lv_lcd.c` | LCD 刷新驱动（SPI/DMA） |
| `lv_ex_data.c` | 数据绑定机制（可选，参考下方说明） |

---

## 1. 最小化移植步骤

### 步骤 1: 复制必要文件到你的项目

```
你的项目/
├── src/
│   ├── schrift.c      # TTF 渲染库（必须）
│   ├── schrift.h      # TTF 渲染库头文件（必须）
│   ├── ttf_cache.c    # LRU 缓存管理（必须）
│   └── my_font.c      # 你的字体数据（必须，由 gen_ttf.py 生成）
└── main.c             # 你的主程序
```

### 步骤 2: 在 main.c 中初始化

```c
#include "rtthread.h"
#include "littlevgl2rtt.h"
#include "schrift.h"

SFT *g_font;  // 全局字体指针

int main(void)
{
    rt_err_t ret;

    /* 1. 初始化 LVGL + LCD 驱动（必须） */
    ret = littlevgl2rtt_init("lcd");
    if (ret != RT_EOK) {
        rt_kprintf("LVGL init failed: %d\n", ret);
        return ret;
    }

    /* 2. 加载 TTF 字体（必须） */
    g_font = load_ttf((void *)g_ttf_font, g_ttf_font_size);
    if (!g_font) {
        rt_kprintf("TTF load failed!\n");
        return -1;
    }

    /* 3. 在这里创建你的 UI */

    /* 4. 主循环（必须） */
    while (1) {
        uint32_t ms = lv_task_handler();
        rt_thread_mdelay(ms);
    }
}
```

> **注意**: 如果需要使用 Sifli SDK 的数据绑定机制（`lv_ex_data_create`、`lv_ex_bind_data` 等），
> 才需要调用 `lv_ex_data_pool_init()`。对于纯 TTF 渲染场景，可以不加。

### 步骤 3: 使用 TTF 字体显示文字

```c
void show_text(const char *text, int y, int font_size)
{
    lv_obj_t *canvas;
    int i = 0, x_off = 20;

    // 计算画布大小
    int buf_size = LV_IMG_BUF_SIZE_TRUE_COLOR(LV_HOR_RES, font_size * 2);
    uint8_t *buf = rt_calloc(1, buf_size);

    // 创建画布
    canvas = lv_canvas_create(lv_scr_act());
    lv_canvas_set_buffer(canvas, buf, LV_HOR_RES, font_size * 2, LV_IMG_CF_TRUE_COLOR);

    // 逐字符渲染
    lv_draw_img_dsc_t draw_dsc;
    lv_draw_img_dsc_init(&draw_dsc);
    draw_dsc.recolor = lv_color_white();

    lv_img_dsc_t img = {0};
    img.header.cf = LV_IMG_CF_INDEXED_1BIT;

    do {
        uint32_t letter = _lv_txt_encoded_next(text, &i);
        int width, height, y_offset;
        uint8_t *pixels = sft_get_glyph(g_font, letter, font_size, &width, &height, &y_offset);

        if (pixels) {
            img.header.w = width;
            img.header.h = height;
            img.data_size = LV_IMG_BUF_SIZE_INDEXED_1BIT(width, font_size);
            img.data = pixels;

            // 设置调色板
            lv_img_buf_set_palette(&img, 1, lv_color_white());
            lv_img_buf_set_palette(&img, 0, lv_color_black());

            // 绘制字符
            lv_canvas_draw_img(canvas, x_off, font_size - height - y_offset, &img, &draw_dsc);
            lv_img_cache_invalidate_src(&img);
            x_off += width + 2;
        }
    } while (text[i]);

    // 显示画布
    lv_obj_align(canvas, LV_ALIGN_TOP_LEFT, 0, y);
    lv_obj_invalidate(canvas);
}

// 使用示例
show_text("你好，世界", 40, 30);   // 30px 中文
show_text("Hello World", 100, 24); // 24px 英文
```

---

## 2. TTF 文件转 C 数组

### 使用 gen_ttf.py 转换

```bash
# 转换字体文件为 C 数组
python disk/gen_ttf.py -i disk/test.ttf -o src/my_font.c -n g_ttf_font
```

### gen_ttf.py 参数说明

| 参数 | 说明 | 默认值 |
|------|------|--------|
| `-i, --input` | 输入 TTF 文件路径 | 必填 |
| `-o, --output` | 输出 C 文件路径 | 必填 |
| `-n, --name` | C 数组变量名 | `g_ttf_font` |
| `-s, --size` | 最小字体大小筛选 | 0（不过滤） |

---

## 3. 缓存配置

在 `ttf_cache.c` 中修改：

```c
// Hash 表大小（必须是 2 的幂）
#define SFT_HASH_TABLE_NUMBER       256

// 最大缓存字符数
#define MAX_UNICODE_CACHED_NUMBER   1024
```

**内存计算**: 每个缓存字符占用约 `(width * height / 8) + 16` 字节

---

## 4. SDK 初始化详解

### littlevgl2rtt_init("lcd")

> 文件位置: `SiFli-SDK/middleware/lvgl/littlevgl2rtt.c`

完成以下初始化：

| 步骤 | 功能 | 说明 |
|------|------|------|
| 1 | LCD 硬件初始化 | 调用 BSP LCD 驱动 |
| 2 | 帧缓冲配置 | buf1_1/buf1_2（SRAM）+ buf2_1（PSRAM） |
| 3 | 显示驱动注册 | `lv_disp_drv_register()` |
| 4 | 输入设备注册 | 触摸、按键等 |
| 5 | 启动 LVGL 定时器 | 周期性调用 `lv_task_handler()` |

### lv_ex_data_pool_init()（可选）

> 文件位置: `SiFli-SDK/middleware/lvgl/lvsf/lv_ex_data.c`

**仅当使用数据绑定机制时需要调用**。

```c
void lv_ex_data_pool_init(void)
{
    rt_sem_init(&data_sema, "lv_data", 1, RT_IPC_FLAG_FIFO);           // 创建信号量
    _lv_ll_init(&lv_ex_not_upd_data, sizeof(lv_ex_data_t));           // 未更新数据链表
    _lv_ll_init(&lv_ex_updated_data, sizeof(lv_ex_data_t));           // 已更新数据链表
}
```

**用途**：Sifli SDK 提供的数据绑定框架，用于实现类似 MVVM 的数据驱动 UI 更新。

```c
// 数据绑定示例（如果需要）
lv_ex_data_t *counter = lv_ex_data_create("cnt", LV_EX_DATA_INT32);
lv_ex_bind_data(counter, &(lv_ex_binding_t){
    .target = label,
    .setter = (void *)lv_label_set_text,
    .arg_type = LV_EX_DATA_INT32
});
lv_ex_data_set_value(counter, &(int){100});  // label 自动更新
```

**纯 TTF 渲染场景**：可以省略此调用。

### lcd_sema - LCD 刷新信号量

> 文件位置: `SiFli-SDK/middleware/lvgl/lv_drivers/lv_lcd.c`

**自动创建**，无需手动调用。用于防止 DMA 刷新覆盖：

```c
// 在 lv_lcd_init() 中自动创建
rt_sem_init(&lcd_sema, "lv_lcd", 1, RT_IPC_FLAG_FIFO);
```

**工作原理**：

```
LVGL 触发刷新              DMA 传输完成              LVGL 触发刷新
     │                          │                          │
     ▼                          ▼                          ▼
rt_sem_take() ───── 等待 ─────→ rt_sem_release() ─────→ take 成功
     │                          │                          │
     ▼                          ▼                          ▼
  开始刷新                   允许下一次刷新          开始下一帧刷新
```

**防止的问题**：上一帧 DMA 还没发完，下一帧就开始发，导致数据覆盖。

| 信号量 | 保护对象 | 创建位置 |
|--------|----------|----------|
| `data_sema` | 数据绑定链表 | `lv_ex_data_pool_init()` |
| `lcd_sema` | LCD 刷新缓冲区 | `lv_lcd_init()`（自动） |

---

## 5. 文件系统挂载（可选）

如果需要从文件加载 TTF：

```c
#ifndef _WIN32
#include "drv_flash.h"
#include "dfs_elm.h"

int mnt_init(void)
{
    char *name[2] = {0};

#ifdef RT_USING_SDIO
    int sd_state = mmcsd_wait_cd_changed(3000);
    if (MMCSD_HOST_PLUGED == sd_state) {
        name[0] = "sd0";
    }
#endif

    name[1] = "flash0";
    register_mtd_device(FS_REGION_START_ADDR, FS_REGION_SIZE, name[1]);

    for (int i = 0; i < 2; i++) {
        if (name[i] && dfs_mount(name[i], "/", "elm", 0, 0) == 0) {
            rt_kprintf("Mount %s success\n", name[i]);
        }
    }
    return RT_EOK;
}
INIT_ENV_EXPORT(mnt_init);
#endif
```

---

## 6. 常见问题

### Q: 中文字符显示为方框
**A**: 
1. 检查 TTF 字体是否包含中文字符
2. 检查源文件编码（UTF-8）
3. 检查 `sft_get_glyph()` 返回值

### Q: 内存不足
**A**: 
1. 减小 `MAX_UNICODE_CACHED_NUMBER`
2. 使用更小的 TTF 字体文件
3. 开启 1bit 颜色模式

### Q: 刷新慢
**A**: 
1. 增大 SPI LCD 时钟频率
2. 减小刷新区域
3. 启用 DMA 传输

### Q: 编译报错 "undefined reference to 'load_ttf'"
**A**: 确保 `ttf_cache.c` 和 `schrift.c` 已加入编译

---

## 7. 内存占用分析

| 组件 | 占用内存 | 说明 |
|------|----------|------|
| TTF 文件 | ~11KB | 嵌入在 Flash 中的二进制数据 |
| 字符缓存 | 动态 | 每字符约 `(width * height / 8) + 16` 字节 |
| PSRAM 帧缓冲 | 屏幕分辨率 × 2 字节 | 如 240×240 × 2 = 115KB |
| SRAM 绘制缓冲 | 屏幕宽度 × 10 行 × 2 字节 | 如 240 × 10 × 2 = 4.8KB |

---

## 8. 参考资料

- [LVGL 官方文档](https://docs.lvgl.io/)
- [Schrift 字体库](https://github.com/tomolt/schrift)
- [SiFli SDK 文档](https://github.com/sifli/SF32LB_SDK)
