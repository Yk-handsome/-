#ifndef __PINS_H__
#define __PINS_H__

// #define LCDC_TE      xxx
#define LCDC_TE      PAD_PA02    // TE 信号引脚 (参考代码需要)
#define LCDC_CS      PAD_PA03
#define LCDC_CLK     PAD_PA04
#define LCDC_DIO0    PAD_PA05
#define LCDC_DIO1    PAD_PA06
#define LCDC_DIO2    PAD_PA07
#define LCDC_DIO3    PAD_PA08   

// QSPI Flash 引脚(暂无用)
#define QSPI_FLASH_CS PAD_PA00  

#define MT3511_SDA PAD_PA39
#define MT3511_SCL PAD_PA40

#define WS2812_SIG 26
#define WS2812_PWR 27

#define LED_BIG_PIN 20

#define PANEL_PWR 38

#define OLD_JBD_BUTTON 0

#define Periph3V3_CTRL 37
#define JBD_PWR_CTRL 38
#define PWR_LED 20
#define JBD_RESET_EN 0 

// #define ENCODER_PIN PAD_PA43
// #define BACK_PIN PAD_PA44
#define ENCODER_PIN 43
#define BACK_PIN 44

// IMU (BMI270) - 陀螺仪
#define IMU_SDA PAD_PA11   // 可以根据需要修改
#define IMU_SCL PAD_PA10
#define IMU_ADDR 0x68 

//深度传感器
#define MS5837_SDA PAD_PA41
#define MS5837_SCL PAD_PA42
#define MS5837_ADDR 0x76

// QMC6309 - 指南针
#define QMC6309_SDA PAD_PA11
#define QMC6309_SCL PAD_PA10
#define QMC6309_ADDR 0x7C       //0x3E << 1

// AW8692 - 触觉反馈马达驱动
#define AW8692_SDA PAD_PA39
#define AW8692_SCL PAD_PA40
#define AW8692_ADDR 0x5A        // AW8692 默认 I2C地址

// MAX17043G - 电池电量计
#define MAX17043_SDA PAD_PA39
#define MAX17043_SCL PAD_PA40
#define MAX17043_ADDR 0x36      // MAX17043G 默认 I2C地址

// OPT3001DNPR - 环境光传感器
#define OPT3001_SDA PAD_PA11
#define OPT3001_SCL PAD_PA10
#define OPT3001_ADDR 0x44       // OPT3001 默认 I2C地址

// I2C2 总线速度 (所有使用 I2C2 的传感器共用)
#define I2C2_SPEED 200000       // 400kHz

#endif
