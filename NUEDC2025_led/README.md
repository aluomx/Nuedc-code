# NUEDC 2025 — 激光跟踪二轴云台

## 项目概述

本项目是 **2025 年 NUEDC **的嵌入式端固件，实现一个**二轴云台激光跟踪系统**。主控为 **TI MSPM0G3507**（Cortex-M0+），基于 TI Driver Library 和 SysConfig 在 Code Composer Studio 中开发。

摄像头模块（K210/K230 OpenMV）实时检测激光光斑的 X/Y 坐标并通过 UART 发送，MCU 运行双 PID 控制回路驱动两个步进电机（底部/上部），持续修正云台姿态以将光斑锁定在目标中心位置。

---

## 硬件平台

| 组件 | 型号 / 类型 | 接口 |
|------|------------|------|
| 主控 | TI MSPM0G3507 (Cortex-M0+) | — |
| 摄像头 | K210 / K230 (OpenMV) | UART1 |
| 步进电机 | 2 轴云台（底部 + 上部） | UART2 / UART3（命令协议） |
| 舵机 | PWM 控制（可选） | TIMG PWM |
| 蓝牙 | HC05（UART 透传） | UART2 |
| 显示屏 | OLED 128×64（SSD1306 兼容） | I2C |
| 按键 & 触发信号 | 4 键 + 2 路外部触发 | GPIO + GPIO 中断 |

---

## 项目结构

```
NUEDC2025_led/
├── empty.c / empty.syscfg      # 主入口 & SysConfig 硬件配置
├── system/
│   ├── board.c/h               # 板级工具（延时、printf、类型宏）
│   ├── task.c/h                # 主任务逻辑 & 运动处理
│   ├── calc.c/h                # PID 控制器库（位置式 PID）
│   ├── interrupt.c/h           # 定时扫描中断 + GPIO 外部触发中断
│   ├── utility.c/h             # 全局状态、PID 参数表、模式枚举
│   └── test.c/h                # UART 命令处理 & 调试函数
├── communicate/
│   └── uart.c/h                # 多路 UART 硬件抽象（UART0/1/2/3）
├── hardware/
│   ├── motor/motor.c/h         # 步进电机云台命令协议（UART）
│   ├── openMV/openMV.c/h       # K210/K230 摄像头坐标数据解析
│   ├── LED_KEY/led_key.c/h     # 4 键扫描 & 3 路 LED 指示
│   ├── OLED/oled.c/h           # OLED 显示驱动（I2C SSD1306）
│   └── SERVO/servo.h           # 舵机 PWM 控制定义
└── targetConfigs/
    └── MSPM0G3507.ccxml        # JTAG/SWD 调试器配置
```

---

## 核心控制架构

### 闭环跟踪回路

```
[OpenMV 摄像头] ──► (X, Y) 坐标 ──► PID_CTR1 (X 轴) ──► 底部云台电机
                          │
                          └──────────────► PID_CTR2 (Y 轴) ──► 上部云台电机
```

| PID 回路 | 轴 | 驱动电机 | 默认参数 |
|----------|-----|---------|----------|
| **PID_CTR1** | X（水平） | 底部云台 | P=0.20, I=0, D=-0.0002 |
| **PID_CTR2** | Y（垂直） | 上部云台 | P=0.17, I=0, D=-0.0003 |

两个 PID 控制器输出带符号的步进脉冲数（`clk`），由电机驱动封装为 13 字节 UART 命令包发送给对应电机驱动板。

### 多段 PID 参数切换（`utility.c`）

系统在 `pidArray[5][2][3]` 中维护 **5 组 PID 参数**，可通过外部触发信号或手动切换。这允许在竞赛不同阶段使用不同的跟踪动态特性。

```c
pidArray[turnFlag] = {
    {P_x, I_x, D_x},   // PID_CTR1 参数
    {P_y, I_y, D_y}    // PID_CTR2 参数
};
```

---

## 摄像头数据协议（`openMV.c`）

K210/K230 OpenMV 通过 UART1 发送 8 字节坐标数据包：

| 字节 | 内容 |
|------|------|
| 0–1 | 当前 X 坐标 (uint16, 大端) |
| 2–3 | 当前 Y 坐标 (uint16, 大端) |
| 4–5 | 中心目标 X 坐标 (uint16, 大端) |
| 6–7 | 中心目标 Y 坐标 (uint16, 大端) |

可通过 `K230_sendCmd(index)` 向摄像头发送指令（index 0–4）。

---

## 电机命令协议（`motor.c`）

步进电机通过自定义 13 字节 UART 命令包控制：

```
[地址] [0xFD] [方向] [速度_H] [速度_L] [加速度] [脉冲_24..16] [脉冲_15..8] [脉冲_7..0] [0x00] [0x00] [0x6B]
```

| 函数 | 说明 |
|------|------|
| `PTZ_setMOV(addr, dir, vel, acc, clk)` | 按指定参数运动 |
| `PTZ_setDirMOV(addr, clk)` | 带符号脉冲数运动（自动判断方向） |
| `PTZ_setDirSpeed(addr, speed)` | 速度模式，带符号 |
| `PTZ_stopSpeed(addr)` | 停止指定电机 |
| `PTZ_cmd(addr, cmd)` | 发送预定义指令：设置零点、回零、使能、失能、强制停止 |

电机地址：`_BROADCAST_PTZ` (0, 广播)、`_BOTTOM_PTZ` (1, 底部)、`_UPPER_PTZ` (2, 上部)。

---

## 中断系统（`interrupt.c`）

| 中断源 | 触发条件 | 动作 |
|--------|----------|------|
| **TIMER_SCAN** | 定时器周期 | 调用 `handleMove()` → `PID_move()` 持续跟踪 |
| **GPIO STA1** | 外部触发信号 1（下降沿） | 清零 `turnFlag`，重新初始化 PID |
| **GPIO STA2** | 外部触发信号 2（下降沿） | `turnFlag++`（>4 回绕到 1），切换 PID 参数组 |

---

## UART 命令行接口（`test.c`）

通过 UART0（USB 串口）可在运行时动态调整 PID 参数：

| 命令 | 参数 | 效果 |
|------|------|------|
| `p` + 4 字节 (float) | 新的 AP1 值 | 设置 PID_CTR1 的 P 增益 |
| `i` + 4 字节 (float) | 新的 AI1 值 | 设置 PID_CTR1 的 I 增益 |
| `d` + 4 字节 (float) | 新的 AD1 值 | 设置 PID_CTR1 的 D 增益 |
| `P` + 4 字节 (float) | 新的 AP2 值 | 设置 PID_CTR2 的 P 增益 |
| `I` + 4 字节 (float) | 新的 AI2 值 | 设置 PID_CTR2 的 I 增益 |
| `D` + 4 字节 (float) | 新的 AD2 值 | 设置 PID_CTR2 的 D 增益 |

---

## 关键全局变量

定义在 `system/utility.c`：

| 变量 | 类型 | 说明 |
|------|------|------|
| `Current_posi[2]` | uint16_t | 摄像头检测到的当前光斑坐标 (X, Y) |
| `Center_posi[2]` | uint16_t | 目标中心坐标 (X, Y) —— PID 的目标值 |
| `runEnable` | uint8_t | PID 控制使能标志 |
| `turnFlag` | volatile uint8_t | 当前 PID 参数组索引 (0–4) |
| `pidArray[5][2][3]` | float | 5 组 (X, Y) × (P, I, D) 参数表 |
| `offset[4]` | uint16_t | 各阶段偏移补偿值 |
| `circle_mode` | bool | 圆形轨迹模式标志 |
| `switch_val` | bool | 模式切换标志 |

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
- **K210/K230 OpenMV 固件** — 摄像头端激光光斑检测（独立模块，不在此仓库中）
