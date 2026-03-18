# 开发修复日志 (Development Fix Log)

## 2026-02-10 修复记录

### 1. 按键引脚定义修复 (Fix: Pin Definitions)
- **问题描述**: 按键无法被 RT-Thread 驱动识别。
- **原因**: `pins.h` 中的 `PAD_PA43` 是底层 HAL 库的宏，不适用于 RT-Thread 的 `rt_pin_mode` 接口（需要 pin index）。
- **通过**: 修改 `src/config/pins.h`，将宏定义改为整数直接量。
  - `ENCODER_PIN`: `43`
  - `BACK_PIN`: `44`

### 2. 按键逻辑优化 (Fix: Key Logic Stuck)
- **问题描述**: 按下按键时逻辑有时卡死，或者触发不灵敏。
- **原因**: 原逻辑在上升沿触发，且缺乏完善的消抖和释放检测。
- **修复**: 修改 `src/tasks/system_tasks.cpp`。
  - 改为 **"按下仅唤醒，松开(Falling Edge)触发动作"**。
  - 增加了松开后的电平再次确认，确保逻辑稳定。

### 3. 系统崩溃修复 (Fix: HAL Assertion/Crash)
- **问题描述**: 在 Gyro 界面按下编码器切换到 Blank 界面时，系统触发 HAL 断言崩溃。
- **原因**: 在 `handle_encoder_key_home_screen` 中，同一帧内连续调用了两次 `lv_tabview_set_act`（一次切 Center Tab，一次切 Setting Tab）。这导致底层图形引擎在第一次传输未完成时被迫进行第二次传输，引发资源冲突。
- **修复**: 
  - 临时方案：注释掉第二次 `lv_tabview_set_act`。
  - 最终方案：使用 `lv_async_call` 异步执行第二次切换，将其推迟到下一帧执行。

### 4. 屏幕闪烁与重绘抖动修复 (Fix: Screen Flickering)
- **问题描述**: 界面刷新时出现严重闪烁。
- **原因**: 任务优先级翻转与总线竞争。自动按键检测任务优先级 (8) 远高于 LVGL 渲染任务 (4)，导致渲染过程中 SPI 传输频繁被高优先级任务打断。
- **修复**: 修改 `src/tasks/task_config.h`。
  - `KEY_DETECTION_TASK_PRIORITY`: 8 -> **4** (与 LVGL 同级)
  - `UI_BUTTON_HANDLER_TASK_PRIORITY`: 7 -> **4**
  - `LVGL_TASK_DELAY_MS`: 1ms -> **5ms** (给 SPI 传输留出更多 CPU 时间)

### 5. 休眠唤醒崩溃修复 (Fix: Crash after Sleep Wakeup)
- **问题描述**: 设备空闲 300 秒进入休眠（Tasks Suspended）后，唤醒时（按键触发）发生 HAL 断言错误 (`bf0_hal_rcc.c`)，导致系统崩溃。
- **原因**: 系统休眠可能导致 LCDC/QSPI 外设时钟关闭或外设复位。直接 Resume `LvglTask` 进行绘制操作时，外设处于未初始化或无时钟状态。
- **修复**: 修改 `src/tasks/system_tasks.cpp`。
  - 在 `idle_task` 的唤醒逻辑中，增加 `LCD_Init(&jbd013);` 调用。
  - 确保在恢复 `LvglTask` 之前重新初始化 LCD 硬件控制器。

### 6. I2C/QSPI 资源冲突导致外设失败 (Fix: I2C Timeout & Bus Conflict)
- **问题描述**: 屏幕在 120 秒自动降低亮度时，日志出现 `MT3511 I2C read failed!`，这表明在调节亮度时发生了总线干扰或时序冲突，也可能是 `idle_task` 裸奔访问 LCDC 硬件打断了其他关键任务。
- **原因**: `idle_task` (空闲任务) 直接调用 `jbd013_brightness_write_reg` 访问 LCDC/QSPI 外设，没有加 `lvglMutex` 锁。如果此时系统正在进行其他高负载操作（甚至只是简单的任务切换），这种非线程安全的硬件访问可能导致总线矩阵暂时挂起或产生电磁噪声，进而影响到同一时间运行的 MT3511 I2C 读取任务。
- **修复**: 在 `src/tasks/system_tasks.cpp` 中，将所有涉及屏幕亮度调节 (`jbd013_brightness_write_reg`) 和 LCD 硬件初始化 (`LCD_Init`) 的操作都用 `rt_mutex_take(lvglMutex, ...)` 保护起来，确保任何时候只有一个任务在操作显示硬件。

