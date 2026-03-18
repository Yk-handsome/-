#ifndef __MT3511_H
#define __MT3511_H

#include "stdint.h"
#include "bf0_hal_i2c.h"
#include "rtthread.h"

// 寄存器地址枚举
enum MT3511_Register_address
{
    Product_ID1     = 0x00,
    Product_ID2     = 0x01,
    Motion_Status   = 0x02,
    Delta_X_Lo      = 0x03,
    Delta_Y_Lo      = 0x04,
    Operation_Mode  = 0x05,
    Configuration   = 0x06,
    Write_Protect   = 0x09,
    Sleep1          = 0x0A,
    Sleep2          = 0x0B,
    Sleep3          = 0x0C,
    RES_X_Lo        = 0x0D,
    RES_Y_Lo        = 0x0E,
    RES_XY_Hi       = 0x0F,
    Delta_XY_Hi     = 0x12,
    FrameAvg        = 0x1A,
    KEY_WP          = 0x7F,
    KEY_DET_CFG     = 0x28,
    KEY_INT_FLAG    = 0x29,
    KEY_STATUS      = 0x2A,
};

// 传感器数据结构体（保持向后兼容）
typedef struct MT3511_Data
{
    int delta_x;
    int delta_y;
    uint8_t Motion_Status;
    uint8_t Delta_X_Lo;
    uint8_t Delta_Y_Lo;
    uint8_t Delta_XY_Hi;
} MT3511_Data;

class MT3511
{
public:
    // 构造函数
    MT3511();

    // 初始化 I2C 和传感器
    bool init();

    // 复位传感器
    void reset();

    // 配置传感器寄存器
    void begin();

    // 读取位移数据
    void readDisplacement();

    // 获取 X 方向位移
    int getDeltaX() const { return data_.delta_x; }

    // 获取 Y 方向位移
    int getDeltaY() const { return data_.delta_y; }

    // 获取运动状态
    uint8_t getMotionStatus() const { return data_.Motion_Status; }

private:
    // 私有 I2C 读写函数
    void writeRegister(uint8_t reg, uint8_t data);
    uint8_t readRegister(uint8_t reg);

    // I2C 句柄
    I2C_HandleTypeDef hi2c_;

    // 传感器数据
    struct {
        int delta_x;
        int delta_y;
        uint8_t Motion_Status;
        uint8_t Delta_X_Lo;
        uint8_t Delta_Y_Lo;
        uint8_t Delta_XY_Hi;
    } data_;

    // 运动标志
    uint8_t motion_flag_;

    // 静态设备地址
    static constexpr uint8_t DEVICE_ADDR = 0x75;  // IDsel_LOW
};

// 全局实例
extern MT3511 mt3511;

#endif //__MT3511_H
