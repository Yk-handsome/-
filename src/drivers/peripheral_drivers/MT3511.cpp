#include "MT3511.h"
#include "pins.h"

#define IDsel_LOW
// 设备地址定义
#ifdef IDsel_HIGH
    #define DEVICE_ADDRESS 0x73
#elif defined(IDsel_LOW)
    #define DEVICE_ADDRESS 0x75
#elif defined(IDsel_Floating)
    #define DEVICE_ADDRESS 0x79
#elif defined(Reverse_Connection)
    #define DEVICE_ADDRESS 0x71
#else
    #define DEVICE_ADDRESS 0x75  // 默认使用 IDsel_LOW
#endif

// 全局实例
MT3511 mt3511;

// 构造函数
MT3511::MT3511()
    : motion_flag_(0)
{
    // 初始化数据
    data_.delta_x = 0;
    data_.delta_y = 0;
    data_.Motion_Status = 0;
    data_.Delta_X_Lo = 0;
    data_.Delta_Y_Lo = 0;
    data_.Delta_XY_Hi = 0;
}

// 初始化 I2C 和传感器
bool MT3511::init()
{
    HAL_StatusTypeDef status;
    uint8_t data = 0;

    // 使能 I2C3 时钟
    HAL_RCC_EnableModule(RCC_MOD_I2C3);

    HAL_PIN_Set(MT3511_SDA, I2C3_SDA, PIN_PULLUP, 1);
    HAL_PIN_Set(MT3511_SCL, I2C3_SCL, PIN_PULLUP, 1);

    // 配置 I2C 句柄
    hi2c_.Instance = I2C3;
    hi2c_.Mode = HAL_I2C_MODE_MASTER;
    hi2c_.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
    hi2c_.Init.ClockSpeed = 400000;  // 400kHz
    hi2c_.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;

    status = HAL_I2C_Init(&hi2c_);
    if (status != HAL_OK) {
        rt_kprintf("MT3511 I2C init failed! ret=%d\n", status);
        return false;
    }

    // 读取 Product ID 进行探活检测
    __HAL_I2C_ENABLE(&hi2c_);
    status = HAL_I2C_Mem_Read(&hi2c_, DEVICE_ADDRESS, Product_ID1, 1, &data, 1, 100);
    __HAL_I2C_DISABLE(&hi2c_);

    if (status != HAL_OK) {
        rt_kprintf("MT3511 I2C通信失败! status=%d\n", status);
        return false;
    }

    // 验证 Product ID (MT3511 的 Product_ID1 应为 0x31)
    if (data != 0x41) {
        rt_kprintf("MT3511 Product ID错误! 期望0x31, 读到0x%02X\n", data);
        return false;
    }

    // rt_kprintf("MT3511 I2C init success! (SDA=%d, SCL=%d)\n", MT3511_SDA, MT3511_SCL);
    return true;
}

// 复位传感器
void MT3511::reset()
{
    writeRegister(0x06, 0x80);
    rt_thread_mdelay(10);
}

// 配置传感器寄存器
void MT3511::begin()
{
    writeRegister(0x09, 0x5A);
    writeRegister(0x7F, 0x5A);
    writeRegister(0x0D, 0x40);
    writeRegister(0x0E, 0x00);
    writeRegister(0x0B, 0x30);
    writeRegister(0x0A, 0x00);
    writeRegister(0x0F, 0x10);
    writeRegister(0x7E, 0x01);
    writeRegister(0x19, 0x0C);
    writeRegister(0x7E, 0x02);
    writeRegister(0x57, 0x86);
    writeRegister(0x28, 0x02);
    writeRegister(0x29, 0x00);
    writeRegister(0x2A, 0x00);
    writeRegister(0x2B, 0x20);
    writeRegister(0x1C, 0x44);
    writeRegister(0x1F, 0x4A);
    writeRegister(0x20, 0x10);
    writeRegister(0x21, 0x10);
    writeRegister(0x75, 0x90);
    writeRegister(0x76, 0x90);
    writeRegister(0x77, 0xA0);
    writeRegister(0x14, 0x10);
    writeRegister(0x1B, 0x72);
    writeRegister(0x52, 0x30);
    writeRegister(0x5C, 0x50);
    writeRegister(0x7E, 0x02);
    writeRegister(0x67, 0x13);
    writeRegister(0x2E, 0x48);
    writeRegister(0x30, 0x2F);
    writeRegister(0x3F, 0x06);
    writeRegister(0x53, 0x06);
    writeRegister(0x34, 0x56);
    writeRegister(0x70, 0x40);
    writeRegister(0x71, 0xE8);
    writeRegister(0x72, 0xCF);
    writeRegister(0x7E, 0x03);
    writeRegister(0x35, 0x03);
    writeRegister(0x30, 0x31);
    writeRegister(0x40, 0x65);
    writeRegister(0x7E, 0x01);
    writeRegister(0x05, 0x10);
}

// 私有：写寄存器
void MT3511::writeRegister(uint8_t reg, uint8_t data)
{
    HAL_StatusTypeDef status;
    uint8_t txData[2] = {reg, data};

    __HAL_I2C_ENABLE(&hi2c_);
    status = HAL_I2C_Master_Transmit(&hi2c_, DEVICE_ADDRESS, txData, 2, 100);
    hi2c_.ErrorCode = HAL_I2C_ERROR_NONE;
    __HAL_I2C_DISABLE(&hi2c_);

    if (status != HAL_OK) {
        rt_kprintf("MT3511 I2C write failed! reg=0x%02X, status=%d\n", reg, status);
    }
}

// 私有：读寄存器
uint8_t MT3511::readRegister(uint8_t reg)
{
    HAL_StatusTypeDef status;
    uint8_t data = 0;

    __HAL_I2C_ENABLE(&hi2c_);
    status = HAL_I2C_Mem_Read(&hi2c_, DEVICE_ADDRESS, reg, 1, &data, 1, 100);
    hi2c_.ErrorCode = HAL_I2C_ERROR_NONE;
    __HAL_I2C_DISABLE(&hi2c_);

    if (status != HAL_OK) {
        rt_kprintf("MT3511 I2C read failed! reg=0x%02X, status=%d\n", reg, status);
    }

    return data;
}

// 读取位移数据
void MT3511::readDisplacement()
{
    static uint8_t times = 0;

    // 读取寄存器
    data_.Motion_Status = readRegister(0x02);  // Motion_Status
    data_.Delta_X_Lo = readRegister(0x03);      // Delta_X_Lo
    data_.Delta_Y_Lo = readRegister(0x04);      // Delta_Y_Lo
    data_.Delta_XY_Hi = readRegister(0x12);     // Delta_XY_Hi

    // 合成位移值
    data_.delta_x = ((uint8_t)data_.Delta_XY_Hi & 0xF0) >> 4;
    data_.delta_x = (data_.delta_x << 8) | data_.Delta_X_Lo;
    data_.delta_y = ((uint8_t)data_.Delta_XY_Hi) & 0x0F;
    data_.delta_y = (data_.delta_y << 8) | data_.Delta_Y_Lo;

    // 处理符号扩展
    if ((data_.delta_x & 0x0800) == 0x0800) {
        data_.delta_x = data_.delta_x - 0x1000;
    }
    if ((data_.delta_y & 0x0800) == 0x0800) {
        data_.delta_y = data_.delta_y - 0x1000;
    }

    // 运动状态检测
    if (data_.Delta_X_Lo == 0 && data_.Delta_Y_Lo == 0 && data_.Delta_XY_Hi == 0) {
        times++;
        if (times >= 2) {
            motion_flag_ = 0;
            times = 0;
        }
    }
}
