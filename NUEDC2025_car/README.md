# NUEDC 2025 — 自主循迹小车

## 项目概述

本项目是 **2025 年 NUEDC **的嵌入式端固件，实现一辆**双轮差速循迹竞速小车**。主控为 **TI MSPM0G3507**（Cortex-M0+），基于 TI Driver Library 和 SysConfig 在 Code Composer Studio 中开发。

小车通过 8 路灰度传感器阵列识别赛道黑线，自动检测 T 字路口并执行转弯，支持圈数计数与定圈自动停车。速度闭环和循迹修正由双层嵌套 PID 控制回路实现。

---

## 硬件平台

| 组件 | 型号 / 类型 | 接口 |
|------|------------|------|
| 主控 | TI MSPM0G3507 (Cortex-M0+) | — |
| 电机驱动 | TB6612 (双 H 桥) | GPIO + PWM (TIMG0) |
| 电机 | WHEELTEC 直流减速电机 (28:1) | PWM |
| 编码器 | 13 线霍尔编码器，2 倍频解码 | GPIO 中断 |
| 灰度传感器 | 8 路数字量（GPIO 直读） | GPIO |
| 姿态传感器 | JY61P（6 轴，I2C） | I2C |
| 姿态传感器（备用） | MPU6050（6 轴 + DMP） | I2C |
| 蓝牙 | HC05（UART 透传） | UART2 |
| 显示屏 | OLED 128×64（SSD1306 兼容） | I2C |
| 按键 | 4 键（OK / NEXT / LAST / CANCEL） | GPIO |

---

## 项目结构

```
NUEDC2025_car/
├── empty.c / empty.syscfg      # 主入口 & SysConfig 硬件配置
├── system/
│   ├── board.c/h               # 板级工具（延时、printf、类型宏）
│   ├── userSetup.h             # 全局常量、传感器/运动策略枚举
│   ├── task.c/h                # 顶层任务调度 & 运行模式
│   ├── motor.c/h               # PWM 输出 & 速度 PID 闭环
│   ├── encode.c/h              # 编码器脉冲计数 & RPM 计算
│   ├── calc.c/h                # PID 控制器库（位置式 PID）
│   ├── interrupt.c/h           # 定时器中断：传感器扫描 & 电机控制
│   ├── util.c                  # 全局运行时状态变量
│   └── test.c/h                # 调试函数 & 交互式测试套件
├── communicate/
│   ├── iic.c/h                 # I2C 硬件抽象
│   └── uart.c/h                # UART 硬件抽象
├── hardware/
│   ├── drive/drive.c/h         # 差速驱动 PWM & 方向控制
│   ├── grey/grey.c/h           # 8 路灰度读取 & 预处理（黑线解算）
│   ├── grey/grey_nm.c/h        # 灰度传感器 I2C 从机地址配置
│   ├── grey/grey_reg.h         # 灰度传感器寄存器映射
│   ├── JY61P/jy61p.c/h         # JY61P 姿态传感器驱动（Roll/Pitch/Yaw）
│   ├── MPU6050/                # MPU6050 驱动（InvenSense DMP 库）
│   ├── HC05/hc05.c/h           # HC05 蓝牙驱动
│   ├── LED_key/LED_key.c/h     # 4 键扫描 & 3 路 LED 指示
│   └── oled/oled.c/h           # OLED 显示驱动（I2C SSD1306）
└── targetConfigs/
    └── MSPM0G3507.ccxml        # JTAG/SWD 调试器配置
```

---

## 核心控制架构

### 双层 PID 控制回路

```
[灰度传感器] ──► 巡线 PID ──► 差速偏移量 ──► [电机驱动]
                                    │
               ┌────────────────────┘
               ▼
         速度 PID ×2 ◄── [编码器]
```

| PID 回路 | 功能 | 输入 | 输出 | 默认参数 |
|----------|------|------|------|----------|
| **巡线 PID** | 保持小车对中黑线 | 灰度偏移量 (2–8) | 左右轮 CCR 差值 | P=5, I=1e-5, D=-1e-5 |
| **速度 PID ×2** | 维持恒定车轮转速 | 编码器脉冲 → RPM | PWM 占空比 (±4000) | Kp=2.6, Ki=1.3, Kd=0 |

### 灰度传感器黑线解算（`grey.c`）

- 并行读取 8 路 GPIO 数字量
- 从最左和最右有信号通道的中点计算黑线质心位置（映射到 2–8）
- T 字路口检测：≥3 路同时检测到黑线时置位 `flag_turn`
- 丢线处理：全白时保持上一次的有效偏移量

### 定时器中断（`interrupt.c`）

| 中断源 | 频率 | 职责 |
|--------|------|------|
| **TIMER_SPEED** (TIMG0) | 100 Hz（10 ms） | 读编码器 → 算 RPM → 速度 PID → 设 PWM |
| **TIMER_SCAN** (TIMG1) | 可配置 | 读灰度 → 巡线 PID → 差速控制 |

---

## 运行模式（`task.c`）

主入口函数 `grey_open()` 提供三种模式，通过按键选择：

| 模式 | 名称 | 行为 |
|------|------|------|
| **1** | 自动计圈 | 巡线行驶，检测 T 字路口自动定点左转，累计 `targetLap × 4` 次转弯后停车 |
| **2** | 辅助起步 | 与模式 1 相同，但先执行一段直行 + 首次左转 |
| **3** | GPIO 信号测试 | 按键手动触发 `start_flag` 和 `turn_flag` 两个 GPIO 输出信号 |

运行流程：
1. 按键选择运行模式
2. 按键设置目标圈数（1–N 圈）
3. 按 OK 确认，开始行驶

---

## 调试 & 测试功能（`test.c`）

项目内置丰富的交互式调试工具：

- **`testpwm()`** — PWM / 速度闭环在线测试
- **`pidDebugMode()` / `pidDebugMode_angle()`** — 按键实时调整 PID（P/I/D 步进），OLED 反馈
- **`setPWMwithkey()`** — 按键独立控制两轮速度
- **`test_grey()` / `test_angle()`** — 单传感器验证
- **`go_circle1()` / `go_slash()`** — 巡线 + 角度修正混合路径测试
- **`MPU_GREY_TIMint_test()`** — 传感器 + 中断综合测试

---

## 关键全局变量

定义在 `system/util.c` 和 `system/userSetup.h`：

| 变量 | 类型 | 说明 |
|------|------|------|
| `CUR_GREY` | int | 当前灰度偏移量 (2–8) |
| `CUR_YAW` | float | JY61P 当前偏航角 |
| `run_DISABLE` | uint8_t | bit0=自动暂停, bit1=手动暂停 |
| `move_MODE` | uint8_t | 0x01=角度循迹, 0x02=黑线循迹 |
| `flag_turn` | bool | T 字路口检测标志 |
| `grey_turn_flag` | int | 累计转弯次数 |
| `targetLap` | int | 目标圈数 × 4 |

---

## 构建方法

本项目基于 **TI Code Composer Studio (CCS) Theia** + MSPM0 SDK：

1. 打开 CCS Theia → 从此目录导入项目
2. 确认 `empty.syscfg` 配置目标为 MSPM0G3507
3. 编译 Debug 配置
4. 通过 XDS-110 JTAG/SWD 调试器烧录

---

## 依赖项

- **TI MSPM0 SDK** (DriverLib) — 外设驱动库
- **InvenSense eMPL** (`inv_mpu.c` / `inv_mpu_dmp_motion_driver.c`) — MPU6050 DMP 姿态融合
- **WHEELTEC 电机控制参考** (`motor.c`) — 速度 PID 参考 WHEELTEC 方案
