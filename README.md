# MSPM0G3507 智能车竞赛

基于 TI MSPM0G3507 + 逐飞(SeekFree)开源库的智能车竞赛项目，使用 FreeRTOS 多任务架构、GCC+CMake 工具链。

## 硬件配置

| 资源 | 引脚 | 说明 |
|------|------|------|
| 系统时钟 | - | SYSOSC 32MHz → SYSPLL → 80MHz MCLK |
| UART0 | PA10(TX) PA11(RX) | 调试串口 115200 |
| UART3 | PA14(TX) PA13(RX) | 循迹模块通信 |
| 左电机 PWM | PB4 | TIM_A1 CH0, 20kHz |
| 左电机 IN1/IN2 | PB0/PB5 | 方向控制 |
| 左编码器 | PB10(EA) PB11(EB) | GPIO 中断计数 |
| 右电机 PWM | PB1 | TIM_A1 CH1, 20kHz |
| 右电机 IN1/IN2 | PB9/PB8 | 方向控制 |
| 右编码器 | PB12(EA) PB13(EB) | GPIO 中断计数 |
| 舵机1 | PA28 | TIM_G7 CH0, 50Hz |
| 舵机2 | PA31 | TIM_G7 CH1, 50Hz |
| 电池 ADC | PA22 | ADC0 CH7, 1:11 分压 |
| IMU | PA8(SCL) PA9(SDA) | 软 I2C, 地址 0x23 |
| OLED | PB2(SCL) PB3(SDA) | 软 I2C, 地址 0x3C |
| 按键 | PB6 PB7 PB14 PB15 | 上拉输入 |
| LED | PA0 | 推挽输出 |

## 任务架构 (FreeRTOS)

| 任务 | 优先级 | 栈 | 功能 |
|------|--------|-----|------|
| vector_pid | 4 | 1024 | 速度 PID 闭环 + 转向控制 |
| imu | 3 | 512 | IMU 姿态读取 (200Hz) |
| tracking | 3 | 384 | 循迹模块数据解析 |
| key | 3 | 256 | 按键调速 |
| servo | 2 | 512 | 舵机控制 |
| oled | 2 | 768 | OLED 显示 |
| led | 1 | 128 | 心跳灯 |

## 构建

```powershell
# 配置 (Debug)
cmake --preset Debug

# 编译
cmake --build build/Debug

# 烧录
pwsh -File flash.ps1 -BuildType Debug
```

### 依赖
- `arm-none-eabi-gcc` (arm-gnu-toolchain)
- `cmake` ≥ 3.22
- `ninja`
- `openocd` (XDS110 调试器)

## 调试打印

通过 `app/inc/debug_print.h` 中的宏控制各任务打印开关：

```c
#define DEBUG_IMU_TASK      1   // IMU 姿态数据
#define DEBUG_TRACKING_TASK 0   // 循迹模块数据 (高频)
#define DEBUG_VECPID_TASK   1   // 速度/电压 PID 数据
```

## 修复记录

本工程从逐飞库手动 SDK 裸操作迁移为统一使用 `clock_init(SYSTEM_CLOCK_80M)`，主要修复：

1. **时钟**: 主频从 SYSOSC 32MHz 改为 SYSPLL 80MHz，修复所有外设时钟
2. **UART 乱码**: 修复逐飞库 UART0 波特率除数（BUSCLK=80MHz 非 40MHz）
3. **ADC 不读**: 替换为逐飞 `adc_init/convert`，ADC 时钟 10MHz
4. **电机不转**: 定时器上电（`clock_reset` 内部处理）
5. **任务创建失败**: `FreeRTOSConfig.h` 堆从 8KB 改为 22KB
6. **编码器不读数**: 补上 `NVIC_EnableIRQ(GPIOB_INT_IRQn)`
7. **printf 浮点**: 加 `-u _printf_float` + C 库堆 2KB
