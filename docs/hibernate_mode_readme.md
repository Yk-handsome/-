# 休眠模式 (Hibernate) 详解

## 目录
1. [概述](#概述)
2. [相关引脚定义](#相关引脚定义)
3. [休眠触发方式](#休眠触发方式)
4. [唤醒检测流程](#唤醒检测流程)
5. [进入休眠的完整流程](#进入休眠的完整流程)
6. [关键函数说明](#关键函数说明)
7. [时序图](#时序图)
8. [注意事项](#注意事项)

---

## 概述

本系统的休眠模式基于 **Bouffaleal BL-HWC-G1L (SF32LB52)**芯片的 **Hibernate (深度休眠)** 机制实现。

休眠模式是一种极低功耗状态，几乎关闭所有外设，仅通过特定引脚的电平变化来唤醒设备。

---

## 相关引脚定义

在 `src/config/pins.h` 中定义：

| 引脚名称 | 引脚编号 | 用途 |
|---------|---------|------|
| `BACK_PIN` | 44 | 返回键按键引脚，用于触发休眠和唤醒 |
| `ENCODER_PIN` | 43 | 编码器按键（本次休眠功能未使用） |
| `WS2812_PWR` | 27 | RGB彩灯电源控制 |
| `Periph3V3_CTRL` | 37 | 3.3V外设电源控制 |
| `JBD_PWR_CTRL` | 38 | JBD电池保护板电源控制 |
| `LED_BIG_PIN` | 20 | 大LED灯（PWM控制） |

---

## 休眠触发方式

系统支持 **两种方式** 触发休眠：

### 方式一：长按 BACK 键 3 秒

在 `key_detection()` 任务中检测（第138行）：

```cpp
// src/tasks/system_tasks.cpp - key_detection()
if (press_duration >= KEY_POWER_OFF_TIMEOUT_MS && !back_long_triggered)
{
    enter_hibernate_flag = 1;  // 设置休眠标志
    back_long_triggered = 1;
    rt_kprintf("BACK Long Press Detected (Hibernate Triggered)\n");
}
```

- **超时时间**：`KEY_POWER_OFF_TIMEOUT_MS = 3000ms`（3秒）
- **标志位**：`enter_hibernate_flag`

### 方式二：短按 BACK 键释放后

在 `ui_button_handler_task()` 任务中检测：

```cpp
// src/tasks/display_tasks.cpp - ui_button_handler_task()
if(enter_hibernate_flag == 1)
{
    enter_hibernate_flag = 0;  // 清除标志
    rt_kprintf("进入[休眠]模式...\n");
    rt_thread_mdelay(20);
    enter_hibernate_mode();   // 直接调用进入休眠函数
}
```

**注意**：这里的逻辑稍显混乱——方式一设置标志后在display_tasks中清除并执行休眠，方式二实际上在key_detection中直接设置了flag。

---

## 唤醒检测流程

在 `main()` 函数启动时立即调用：

```cpp
// src/main.cpp
int main(void)
{
    // 检查休眠唤醒条件 (必须在最前面调用)
    check_hibernate_wakeup_condition();
    // ...
}
```

### `check_hibernate_wakeup_condition()` 函数详解

```cpp
void check_hibernate_wakeup_condition(void)
{
    // 1. 获取上电模式
    u32 boot_mode = SystemPowerOnModeGet();   // 获取上电模式
    
    // 2. 判断是否为从休眠模式唤醒
    if (boot_mode == PM_HIBERNATE_BOOT)
    {
        // ===== 休眠唤醒后的处理 =====
        
        // 重新配置按键引脚（休眠时可能改变了引脚状态）
        HAL_PIN_Set(PAD_PA00 + BACK_PIN, pin_function(GPIO_A0 + BACK_PIN), PIN_NOPULL, 1);
        rt_pin_mode(BACK_PIN, PIN_MODE_INPUT);
        
        // 等待用户长按BACK键来确认唤醒
        u32 press_duration = 0;
        
        while (press_duration < 1500)  // 1.5秒
        {
            if (rt_pin_read(BACK_PIN) == 1)  // 按键按下
            {
                rt_thread_mdelay(10); 
                press_duration += 10;
            }
            else  // 按键释放 = 用户不想唤醒
            {
                rt_kprintf("没到时间回去睡觉吧你\n");
                enter_hibernate_mode();    // 重新进入休眠
            }
        }
        // 按键持续按下超过1.5秒，正常唤醒退出等待
    }
}
```

### 唤醒流程解读

| 步骤 | 说明 |
|------|------|
| 1. 获取启动模式 | `SystemPowerOnModeGet()` 返回启动原因 |
| 2. 判断休眠唤醒 | `PM_HIBERNATE_BOOT` 表示从休眠唤醒 |
| 3. 重新配置引脚 | 休眠期间引脚状态可能丢失，需要重新配置 |
| 4. 等待确认 | 用户需要长按BACK键1.5秒才确认唤醒 |
| 5. 提前释放 | 如果用户提前释放按键，说明不想唤醒，重新进入休眠 |

---

## 进入休眠的完整流程

`enter_hibernate_mode()` 函数执行以下步骤：

```cpp
void enter_hibernate_mode(void)
{
    // ===== 第1步：打印日志 =====
    rt_kprintf("Entering Hibernate mode...\n");
    
    // ===== 第2步：关闭所有外设电源 =====
    LED_BIG_Stop();              // 关闭大LED灯（PWM停止+引脚拉低）
    rt_pin_write(WS2812_PWR, PIN_LOW);    // 关闭RGB彩灯
    rt_pin_write(Periph3V3_CTRL, PIN_LOW); // 关闭3.3V外设电源
    rt_pin_write(JBD_PWR_CTRL, PIN_LOW);   // 关闭JBD电池保护板电源
    
    // ===== 第3步：等待按键释放 =====
    // 确保唤醒按键已经释放，避免卡在休眠中
    while (rt_pin_read(BACK_PIN) == 1)
    {
        rt_thread_mdelay(10);
    }
    
    // ===== 第4步：配置唤醒引脚 =====
    // 选择BACK_PIN作为唤醒引脚，使用高电平唤醒
    HAL_PMU_SelectWakeupPin(0, HAL_HPAON_QueryWakeupPin(hwp_gpio1, BACK_PIN));
    HAL_PMU_EnablePinWakeup(0, AON_PIN_MODE_HIGH);
    
    // ===== 第5步：关闭RGB灯引脚 =====
    // 将WS2812_PWR引脚配置为模拟输入，降低功耗
    HAL_PIN_Set(PAD_PA00 + WS2812_PWR, pin_function(GPIO_A0 + WS2812_PWR), PIN_ANALOG_INPUT, 0);
    
    // ===== 第6步：关闭中断 =====
    // 禁用所有中断，防止唤醒后异常
    rt_hw_interrupt_disable();
    
    // ===== 第7步：关闭外设LDO =====
    // 关闭所有外设低压差稳压器，进一步降低功耗
    HAL_PMU_ConfigPeriLdo(PMU_PERI_LDO3_3V3, false, false);
    HAL_PMU_ConfigPeriLdo(PMU_PERI_LDO2_3V3, false, false);
    HAL_PMU_ConfigPeriLdo(PMU_PERI_LDO_1V8, false, false);
    
    // ===== 第8步：进入休眠模式 =====
    // 这里是真正的休眠指令，执行后CPU停止运行
    HAL_PMU_EnterHibernate();
}
```

---

## 关键函数说明

| 函数名 | 位置 | 功能 |
|--------|------|------|
| `check_hibernate_wakeup_condition()` | system_tasks.cpp | 检查唤醒条件，处理从休眠唤醒的确认流程 |
| `enter_hibernate_mode()` | system_tasks.cpp | 执行完整的进入休眠流程 |
| `SystemPowerOnModeGet()` | BSP库 | 获取启动模式，判断是正常启动还是休眠唤醒 |
| `HAL_PMU_SelectWakeupPin()` | HAL库 | 选择哪个引脚作为唤醒源 |
| `HAL_PMU_EnablePinWakeup()` | HAL库 | 使能引脚唤醒功能，配置触发方式（高/低电平） |
| `HAL_PMU_ConfigPeriLdo()` | HAL库 | 配置外设LDO开关 |
| `HAL_PMU_EnterHibernate()` | HAL库 | 执行进入深度休眠指令 |
| `LED_BIG_Stop()` | WS2812.cpp | 停止大LED灯 |

---

## 时序图

### 触发休眠流程

```
用户长按BACK键(>3秒)
           │
           ▼
┌─────────────────────────┐
│  key_detection()       │
│  检测到长按，设置flag   │
└─────────────────────────┘
           │
           ▼ (通过全局变量传递)
┌─────────────────────────┐
│  ui_button_handler_task│
│  检测到flag被设置       │
│  调用enter_hibernate_   │
│  mode()                 │
└─────────────────────────┘
           │
           ▼
┌─────────────────────────┐
│  关闭LED/电源/外设      │
│  配置唤醒引脚           │
│  关闭LDO                │
│  HAL_PMU_EnterHibernate│
└─────────────────────────┘
           │
           ▼
       [CPU停止运行]
```

### 唤醒流程

```
上电 / 复位
    │
    ▼
┌─────────────────────────┐
│  main()                 │
│  check_hibernate_       │
│  wakeup_condition()     │
└─────────────────────────┘
    │
    ├─── 正常启动 ──→ 继续执行 system_init()
    │
    └─── 休眠唤醒 ──→ 等待长按BACK键1.5秒确认
                        │
                        ├── 提前释放 → 重新进入休眠
                        │
                        └── 按住超过1.5秒 → 正常唤醒
```

---

## 注意事项

1. **唤醒引脚配置**：休眠前必须配置唤醒引脚，否则无法唤醒
2. **按键状态**：进入休眠前会等待按键释放，避免卡死
3. **电源控制**：休眠时会关闭所有外设电源，包括JBD电池保护板
4. **LDO关闭**：关闭外设LDO可以进一步降低功耗
5. **中断处理**：休眠前关闭中断，防止唤醒后异常
6. **确认机制**：从休眠唤醒时要求长按1.5秒确认，防止误触发

---

## 相关配置参数

在 `src/tasks/task_config.h` 中：

```cpp
#define KEY_POWER_OFF_TIMEOUT_MS          3000   // BACK键长按触发休眠时间(毫秒)
```

在 `src/config/global_vars.cpp` 中：

```cpp
uint8_t enter_hibernate_flag = 0;  // 进入休眠模式标志
```
