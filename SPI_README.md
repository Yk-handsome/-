# SF32LB52x SPI 驱动使用指南

本文档介绍如何在 SF32LB52x 系列芯片上配置和使用 SPI（Serial Peripheral Interface）接口。

## 目录

- [1. 概述](#1-概述)
- [2. 软件配置](#2-软件配置)
- [3. 硬件连接与引脚配置](#3-硬件连接与引脚配置)
- [4. RT-Thread SPI 设备驱动](#4-rt-thread-spi-设备驱动)
- [5. HAL 层 API](#5-hal-层-api)
- [6. 完整代码示例](#6-完整代码示例)
- [7. 常见应用场景](#7-常见应用场景)
- [8. 注意事项](#8-注意事项)
- [9. 参考资料](#9-参考资料)

---

## 1. 概述

SF32LB52x 系列芯片的 SPI 外设具有以下特性：

| 特性 | 说明 |
|------|------|
| **支持模式** | 主机模式 (Master) / 从机模式 (Slave) |
| **最大速率** | 最高 24 Mbps |
| **数据宽度** | 支持 8-bit 和 16-bit 帧格式 |
| **传输模式** | 标准 SPI、Dual SPI (DSPI)、Quad SPI (QSPI) |
| **DMA 支持** | 支持 RX 和 TX 的 DMA 传输 |
| **中断支持** | 支持中断式的 RX 和 TX |

---

## 2. 软件配置

### 2.1 宏定义配置

在项目的 `rtconfig.h` 文件中，确保开启以下宏定义：

```c
// ========== SPI 基础配置 ==========
#define BSP_USING_SPI              1   // 开启 SPI 总线
#define BSP_USING_SPI1             1   // 开启 SPI1 接口
#define BSP_USING_SPI2             0   // 根据需要开启 SPI2

// ========== DMA 传输配置 (可选) ==========
#define BSP_SPI1_TX_USING_DMA      1   // SPI1 TX 通道使用 DMA
#define BSP_SPI1_RX_USING_DMA      1   // SPI1 RX 通道使用 DMA
#define BSP_SPI2_TX_USING_DMA      0   // SPI2 TX 通道使用 DMA
#define BSP_SPI2_RX_USING_DMA      0   // SPI2 RX 通道使用 DMA
```

### 2.2 Menuconfig 配置

也可以通过图形化菜单进行配置：

```bash
# 执行 menuconfig
menuconfig --board=sf32lb52-lcd_n16r8
```

配置路径：
```
Hardware Drivers Config  --->
    [*] SPI  --->
        [*] Enable SPI1
        [*] Enable SPI1 TX DMA (可选)
        [*] Enable SPI1 RX DMA (可选)
```

> **注意**：在 menuconfig 中选择 DMA 只表示驱动支持 DMA，实际是否使用 DMA 取决于 `rt_device_open` 时传入的标志。

---

## 3. 硬件连接与引脚配置

### 3.1 SPI1 标准引脚分配

SF32LB52x 开发板（如 sf32lb52-lcd）的标准 SPI1 映射如下：

| 功能 | 芯片引脚 | 引脚名称 | 说明 |
|------|----------|----------|------|
| **MOSI** | PA_24 | SPI1_DIO | 数据输出 |
| **MISO** | PA_25 | SPI1_DI | 数据输入 |
| **CLK** | PA_28 | SPI1_CLK | 时钟信号 |
| **CS** | PA_29 | SPI1_CS | 芯片选择 |

### 3.2 引脚初始化代码

```c
#include "bf0_hal.h"

/**
 * @brief 初始化 SPI1 引脚
 */
void spi1_pin_init(void)
{
    // 配置 SPI1 引脚为相应功能
    HAL_PIN_Set(PAD_PA24, SPI1_DIO,   PIN_PULLDOWN, 1);  // MOSI
    HAL_PIN_Set(PAD_PA25, SPI1_DI,    PIN_PULLUP,   1);  // MISO
    HAL_PIN_Set(PAD_PA28, SPI1_CLK,   PIN_NOPULL,   1);  // CLK
    HAL_PIN_Set(PAD_PA29, SPI1_CS,    PIN_NOPULL,   1);  // CS (可选软件控制)
}
```

### 3.3 软件控制 CS

如果不使用硬件 CS，可以将 CS 配置为普通 GPIO，由软件控制：

```c
#define SPI_CS_PIN     GET_PIN(A, 29)  // PA29

void spi_cs_init(void)
{
    rt_pin_mode(SPI_CS_PIN, PIN_MODE_OUTPUT);
    rt_pin_write(SPI_CS_PIN, PIN_HIGH);  // 初始为高电平（未选中）
}

void spi_cs_activate(void)
{
    rt_pin_write(SPI_CS_PIN, PIN_LOW);   // 低电平选中
}

void spi_cs_deactivate(void)
{
    rt_pin_write(SPI_CS_PIN, PIN_HIGH);  // 高电平取消选中
}
```

---

## 4. RT-Thread SPI 设备驱动

### 4.1 设备名称

| 设备名称 | 对应外设 |
|----------|----------|
| `spi1` | SPI1 总线 |
| `spi2` | SPI2 总线 |
| `spi10` | SPI1 的第 0 个片选设备 |

### 4.2 设备打开标志

```c
// 普通模式
#define RT_DEVICE_FLAG_RDWR

// 中断模式
#define RT_DEVICE_FLAG_RDWR | RT_DEVICE_FLAG_INT_RX | RT_DEVICE_FLAG_INT_TX

// DMA 模式
#define RT_DEVICE_FLAG_RDWR | RT_DEVICE_FLAG_DMA_RX | RT_DEVICE_FLAG_DMA_TX
```

### 4.3 SPI 配置结构体

```c
struct rt_spi_configuration
{
    rt_uint8_t  data_width;   // 数据宽度：8 或 16
    rt_uint8_t  mode;         // SPI 模式
    rt_uint16_t frameMode;    // 帧模式
    rt_uint32_t max_hz;       // 最大时钟频率 (Hz)
};
```

### 4.4 SPI 模式说明

| 模式 | CPOL | CPHA | 说明 |
|------|------|------|------|
| **Mode 0** | 0 | 0 | 上升沿采样（最常用） |
| **Mode 1** | 0 | 1 | 下降沿采样 |
| **Mode 2** | 1 | 0 | 下降沿采样 |
| **Mode 3** | 1 | 1 | 上升沿采样 |

帧模式选项：
- `RT_SPI_MOTO`：Motorola SPI 格式
- `RT_SPI_TI`：TI (SSI) 格式
- `RT_SPI_MICROWIRE`：Microwire 格式

---

## 5. HAL 层 API

### 5.1 核心函数

```c
#include "bf0_hal_spi.h"

/**
 * @brief 初始化 SPI 句柄
 */
HAL_StatusTypeDef HAL_SPI_Init(SPI_HandleTypeDef *hspi);

/**
 * @brief 反初始化 SPI
 */
HAL_StatusTypeDef HAL_SPI_DeInit(SPI_HandleTypeDef *hspi);

/**
 * @brief SPI 发送
 */
HAL_StatusTypeDef HAL_SPI_Transmit(SPI_HandleTypeDef *hspi, uint8_t *pData, uint16_t Size, uint32_t Timeout);

/**
 * @brief SPI 接收
 */
HAL_StatusTypeDef HAL_SPI_Receive(SPI_HandleTypeDef *hspi, uint8_t *pData, uint16_t Size, uint32_t Timeout);

/**
 * @brief SPI 发送和接收
 */
HAL_StatusTypeDef HAL_SPI_TransmitReceive(SPI_HandleTypeDef *hspi, uint8_t *pTxData, uint8_t *pRxData, uint16_t Size, uint32_t Timeout);

/**
 * @brief SPI DMA 发送
 */
HAL_StatusTypeDef HAL_SPI_Transmit_DMA(SPI_HandleTypeDef *hspi, uint8_t *pData, uint16_t Size);

/**
 * @brief SPI DMA 接收
 */
HAL_StatusTypeDef HAL_SPI_Receive_DMA(SPI_HandleTypeDef *hspi, uint8_t *pData, uint16_t Size);
```

### 5.2 回调函数

```c
/**
 * @brief 发送完成回调
 */
__weak void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi);

/**
 * @brief 接收完成回调
 */
__weak void HAL_SPI_RxCpltCallback(SPI_HandleTypeDef *hspi);

/**
 * @brief 发送接收完成回调
 */
__weak void HAL_SPI_TxRxCpltCallback(SPI_HandleTypeDef *hspi);

/**
 * @brief 错误回调
 */
__weak void HAL_SPI_ErrorCallback(SPI_HandleTypeDef *hspi);
```

---

## 6. 完整代码示例

### 6.1 RT-Thread SPI 设备示例

```c
#include "rtthread.h"
#include "rtdevice.h"
#include "board.h"

/* SPI 设备名称 */
#define SPI_DEV_NAME     "spi10"   // spi1 的第 0 个片选设备

/**
 * @brief SPI 传输测试
 */
void spi_trans_test(void)
{
    rt_device_t spi_bus = RT_NULL;
    struct rt_spi_device *spi_dev = RT_NULL;
    struct rt_spi_configuration cfg;
    rt_err_t err_code;
    rt_uint8_t *rx_buff = RT_NULL;
    rt_uint8_t *tx_buff = RT_NULL;
    rt_size_t rw_len = 32;  // 传输长度

    /* 1. 查找 SPI 总线 */
    spi_bus = rt_device_find("spi1");
    if (RT_NULL == spi_bus)
    {
        rt_kprintf("SPI bus not found!\n");
        return;
    }

    /* 2. 查找或挂载 SPI 设备 */
    spi_dev = (struct rt_spi_device *)rt_device_find(SPI_DEV_NAME);
    if (RT_NULL == spi_dev)
    {
        /* 挂载 SPI 设备到总线 */
        err_code = rt_hw_spi_device_attach("spi1", SPI_DEV_NAME, GPIOA, GPIO_PIN_29);
        if (RT_EOK != err_code)
        {
            rt_kprintf("SPI device attach failed!\n");
            return;
        }
        spi_dev = (struct rt_spi_device *)rt_device_find(SPI_DEV_NAME);
    }

    if (RT_NULL == spi_dev)
    {
        rt_kprintf("SPI device not found!\n");
        return;
    }

    /* 3. 打开 SPI 设备 */
    err_code = rt_device_open(&(spi_dev->parent), RT_DEVICE_FLAG_RDWR);
    if (RT_EOK != err_code)
    {
        rt_kprintf("SPI device open failed! err=%d\n", err_code);
        return;
    }

    /* 4. 配置 SPI 参数 */
    cfg.data_width = 8;
    cfg.max_hz = 4000000;  // 4MHz
    cfg.mode = RT_SPI_MASTER | RT_SPI_MSB | RT_SPI_MODE_1;
    cfg.frameMode = RT_SPI_MOTO;  // Motorola 格式

    err_code = rt_spi_configure(spi_dev, &cfg);
    if (RT_EOK != err_code)
    {
        rt_kprintf("SPI configure failed!\n");
        rt_device_close(&(spi_dev->parent));
        return;
    }

    /* 5. 申请内存缓冲区 */
    rx_buff = rt_malloc(rw_len + 2);
    tx_buff = rt_malloc(rw_len + 2);
    if ((RT_NULL == tx_buff) || (RT_NULL == rx_buff))
    {
        rt_kprintf("Memory allocation failed!\n");
        goto cleanup;
    }

    /* 6. 准备发送数据 */
    for (int i = 0; i < rw_len; i++)
    {
        tx_buff[i] = i;  // 填充递增数据
    }

    /* 7. 获取总线和设备 */
    err_code = rt_spi_take_bus(spi_dev);
    if (RT_EOK != err_code) goto cleanup;

    err_code = rt_spi_take(spi_dev);
    if (RT_EOK != err_code)
    {
        rt_spi_release_bus(spi_dev);
        goto cleanup;
    }

    /* 8. 执行 SPI 传输 */
    rt_size_t transferred = rt_spi_transfer(spi_dev, tx_buff, rx_buff, rw_len);
    rt_kprintf("SPI transferred: %d bytes\n", transferred);

    /* 9. 释放总线和设备 */
    rt_spi_release(spi_dev);
    rt_spi_release_bus(spi_dev);

cleanup:
    /* 10. 释放内存 */
    if (RT_NULL != tx_buff) rt_free(tx_buff);
    if (RT_NULL != rx_buff) rt_free(rx_buff);

    /* 11. 关闭设备 */
    rt_device_close(&(spi_dev->parent));
}

/* 导出到 finsh Shell */
MSH_CMD_EXPORT(spi_trans_test, SPI transmission test);
```

### 6.2 HAL 层示例

```c
#include "rtthread.h"
#include "bf0_hal.h"

/* SPI 句柄声明 */
extern SPI_HandleTypeDef hspi1;

/**
 * @brief HAL 层 SPI 传输测试
 */
void hal_spi_test(void)
{
    uint8_t tx_data[] = {0x9F, 0x00, 0x00};  // 读取 ID 指令
    uint8_t rx_data[3] = {0};

    /* 发送并接收数据 */
    HAL_SPI_TransmitReceive(&hspi1, tx_data, rx_data, 3, 1000);

    rt_kprintf("SPI Read ID: %02X %02X %02X\n", rx_data[0], rx_data[1], rx_data[2]);
}

/**
 * @brief SPI 发送完成回调
 */
void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi)
{
    if (hspi->Instance == SPI1)
    {
        rt_kprintf("SPI1 Tx completed!\n");
        // 可以设置信号量或标志来通知任务
    }
}

/**
 * @brief SPI 错误回调
 */
void HAL_SPI_ErrorCallback(SPI_HandleTypeDef *hspi)
{
    if (hspi->Instance == SPI1)
    {
        rt_kprintf("SPI1 Error: %d\n", hspi->ErrorCode);
    }
}
```

### 6.3 读取外部设备 ID 示例

```c
#include "rtthread.h"
#include "rtdevice.h"

/**
 * @brief 读取 SPI Flash ID
 */
void spi_read_flash_id(void)
{
    struct rt_spi_device *spi_dev;
    uint8_t tx_buf[4] = {0x9F};  // 读取 ID 指令
    uint8_t rx_buf[4] = {0};

    /* 查找设备 */
    spi_dev = (struct rt_spi_device *)rt_device_find("spi10");
    if (RT_NULL == spi_dev)
    {
        rt_kprintf("SPI device not found!\n");
        return;
    }

    /* 配置 SPI */
    struct rt_spi_configuration cfg;
    cfg.data_width = 8;
    cfg.max_hz = 20000000;  // 20MHz
    cfg.mode = RT_SPI_MASTER | RT_SPI_MSB | RT_SPI_MODE_0;
    cfg.frameMode = RT_SPI_MOTO;
    rt_spi_configure(spi_dev, &cfg);

    /* 发送指令并接收响应 */
    rt_spi_transfer(spi_dev, tx_buf, rx_buf, 3);

    rt_kprintf("Flash Manufacturer ID: 0x%02X\n", rx_buf[0]);
    rt_kprintf("Flash Memory Type: 0x%02X\n", rx_buf[1]);
    rt_kprintf("Flash Capacity: 0x%02X\n", rx_buf[2]);
}

MSH_CMD_EXPORT(spi_read_flash_id, Read SPI Flash ID);
```

---

## 7. 常见应用场景

### 7.1 SPI 驱动 TF 卡

SDK 中提供了通过 SPI 模式读写 TF 卡的示例。

**关键命令：**
```c
// CMD0: 进入 SPI 模式
// CMD8: 验证电压范围
// CMD10: 读取 CID 信息
// CMD17: 读取数据区块
```

### 7.2 SPI 驱动 LCD 屏幕

对于 LCD 应用，SF32 使用特定的 LCD 控制器（LCDC）：

```c
LCDC_InitTypeDef lcdc_init;
lcdc_init.ItfType = LCD_ITF_TYPE_SPI_QSPI;  // QSPI 接口
lcdc_init.freq = 24000000;  // 24MHz
HAL_LCDC_Init(&lcdc_init);
```

### 7.3 SPI 驱动外部传感器

```c
/* 读取传感器寄存器 */
uint8_t read_register(uint8_t reg_addr)
{
    uint8_t tx_buf[2] = {reg_addr | 0x80, 0};  // 最高位为 1 表示读取
    uint8_t rx_buf[2] = {0};

    rt_spi_transfer(spi_dev, tx_buf, rx_buf, 2);
    return rx_buf[1];
}

/* 写入传感器寄存器 */
void write_register(uint8_t reg_addr, uint8_t value)
{
    uint8_t tx_buf[2] = {reg_addr & 0x7F, value};  // 最高位为 0 表示写入
    rt_spi_transfer(spi_dev, tx_buf, RT_NULL, 2);
}
```

---

## 8. 注意事项

### 8.1 DMA 开销问题

| 数据量 | 建议模式 |
|--------|----------|
| < 16 字节 | 使用中断或轮询模式 |
| 16~256 字节 | 中断模式 |
| > 256 字节 | DMA 模式 |

**原因**：DMA 初始化有一定开销，小数据传输时反而可能降低效率。

### 8.2 电平兼容性

| 项目 | SF32LB52x | 说明 |
|------|-----------|------|
| IO 电平 | 3.3V | 标准工作电压 |
| 容忍电压 | 最高 3.6V | 切勿超过此值 |

> **警告**：若连接 1.8V 外部器件，必须使用电平转换芯片！

### 8.3 SPI 模式匹配

确保主机和从机的 SPI 模式一致，常见模式对照：

| 设备类型 | 常用模式 |
|----------|----------|
| SPI Flash | Mode 0 |
| LCD 控制器 | Mode 0 或 Mode 3 |
| 传感器 | Mode 0 或 Mode 1 |

### 8.4 中断上下文限制

```c
/* 错误示例 - 在中断上下文中调用 */
void SPI_IRQHandler(void)
{
    // 错误：不应在这里调用 rt_spi_transfer
    rt_spi_transfer(spi_dev, tx_buf, rx_buf, len);
}

/* 正确示例 - 设置标志，由任务处理 */
volatile uint8_t spi_rx_done = 0;

void HAL_SPI_RxCpltCallback(SPI_HandleTypeDef *hspi)
{
    spi_rx_done = 1;  // 设置标志
}

void spi_task(void)
{
    while (1)
    {
        if (spi_rx_done)
        {
            spi_rx_done = 0;
            // 处理接收到的数据
        }
        rt_thread_mdelay(10);
    }
}
```

---

## 9. 参考资料

### 官方文档

| 文件 | 链接 |
|------|------|
| SiFli SDK Programming Guide - SPI | https://docs.sifli.com/projects/sdk/latest/en/sf32lb52x/drivers/spi.html |
| SPI Example - TF Card | https://docs.sifli.com/projects/sdk/latest/en/sf32lb52x/example/rt_device/spi/card/README.html |
| HAL API Reference - MPI | https://docs.sifli.com/projects/sdk/latest/sf32lb52x/api/hal/mpi.html |
| SF32LB52-DevKit-LCD (Zephyr) | https://docs.zephyrproject.org/latest/boards/sifli/sf32lb52_devkit_lcd/doc/index.html |

### 其他资源

| 文件 | 链接 |
|------|------|
| SF32 快速点屏指南 | https://www.cnblogs.com/ZhouMo-cc/p/18720393 |
| 立创开发板 SPI-NOR 使用指南 | https://wiki.lckfb.com/zh-hans/hspi-d133ebs/rtos-sdk/memory/spi-nor-operating-guide/parameter-configuration.html |
| LCKFB HSPI SF32LB52 传感器指南 | https://wiki.lckfb.com/zh-hans/hspi-sf32lb52/lckfb-hspi-sf32lb52/sensor.html |

### 相关示例位置

```
SiFli-SDK/
├── example/
│   └── rt_device/
│       └── spi/
│           ├── card/              # TF 卡 SPI 示例
│           └── README.html        # SPI 示例说明
└── drivers/
    └── hal/
        ├── bf0_hal_spi.c          # HAL 层实现
        └── bf0_hal_spi.h          # HAL 层头文件
```

---

## 版本历史

| 版本 | 日期 | 说明 |
|------|------|------|
| v1.0 | 2026-01-20 | 初始版本 |

---

**SiFli Technologies (Nanjing) Co., Ltd**
