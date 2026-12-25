# Day 01｜启动、内存布局与 DWT 测量

在 Keil 打开 `MDK-ARM/Day01_Core_Analysis.uvprojx`。工程以 `GPIO_test` 的 STM32F411RETx、Arm Compiler 5 和 ST-Link/SWD 配置为基础。为便于复现，实验沿用复位后的内部 HSI，标称 16 MHz，并把原工程 LED3 的 PA9 配置为普通推挽输出。请使用原 `GPIO_test` 对应的板子。LED3 按原工程的低电平点亮配置，每对 GPIO 操作结束后回到高电平。

| Keil 目标 | 编译优化 | 输出目录 |
|---|---|---|
| `Day01_O0` | `-O0` | `MDK-ARM/Build/O0/` |
| `Day01_O2` | `-O2` | `MDK-ARM/Build/O2/` |

进入调试时自动更新 Flash 和 `Run to main()` 均已关闭。每次切换目标后，手动构建并执行 Download 再进入 Debug。Download 会将实验固件写入开发板的用户 Flash，需要恢复时重新下载原工程。

## 1. 看启动链和向量表

1. 选择 `Day01_O0`。打开 `MDK-ARM/startup_stm32f411xe.s`，找到 `__Vectors` 和 `Reset_Handler`。给 `Reset_Handler` 的第一条 `LDR`、`SystemInit` 和 `main()` 设断点。
2. 下载后进入 Debug，执行复位。停在第一条 `LDR` 时打开 Memory 窗口，以 32 位显示从 `0x08000000` 开始的内容。第一个字和 MSP 对照，第二个字清掉最低位后和 PC 对照。
3. 运行到 `SystemInit` 和 `main()`。启动汇编中的 `__main` 是 C 运行时入口，可以在反汇编里跟踪，再用 `main()` 断点确认进入应用。
4. 记录 `SCB->VTOR` 或查看地址 `0xE000ED08`。本工程保留了原有的 `SystemInit`，Flash 启动时若 VTOR 读到 `0x00000000`，可对照 `0x00000000` 和 `0x08000000` 的前两个字，观察启动别名。

| 项目 | 真机记录 |
|---|---|
| 向量表第一个字 / MSP | |
| 向量表第二个字 / PC | |
| VTOR | |
| 实际断点顺序 | |

## 2. 对照 Watch、Map 和 Scatter

在 `Core/Src/main.c` 靠近末尾的 `__NOP();` 行设断点。运行到这里，把 `addresses` 加入 Watch，切到十六进制。打开同一目标目录下的 `Day01_Core_Analysis.map`，查看符号和 `Load Region`、`Execution Region`。旁边的 `.sct` 是 Keil 生成的 Scatter 文件。

| Watch | 变量 | 核对方法 | 真机地址 |
|---|---|---|---|
| `addresses[0]` | `g_data` | `.data`，执行地址在 SRAM，初值随 Flash 镜像加载 | |
| `addresses[1]` | `g_bss` | `.bss`，链接表中标记为 ZI | |
| `addresses[2]` | `g_const` | 只读数据，在 Flash | |
| `addresses[3]` | `local_var` | 局部变量取了地址，在 `main()` 活动期间用 Watch 和栈区核对 | |

`g_bss` 使用 Arm Compiler 5 的 `zero_init` 属性显式放进 `.bss`。这个工具链可能将小的零初始化对象和普通 RW 数据合并，分类以 Map 为准。

## 3. 测 DWT 周期

在测量完成处的 `__NOP();` 查看 `bench_ok`、`bench_clock_hz`、`cycles_hal` 和 `cycles_reg`。每种方法重复三次，每次执行 1000 对置位和复位。测量区间内连续运行。若 `bench_ok` 为 0，先确认 ST-Link 已连到实物并检查 DWT 是否运行。

切换到 `Day01_O2` 后重新下载再测，保持同一块板和同一引脚。总时间（微秒）等于周期数乘以 1,000,000 再除以 `bench_clock_hz`。HAL/BSRR 耗时比可用各自三次周期数的中位数相除。测量包含循环和末尾的同步屏障；用 Disassembly 窗口观察 HAL 循环里的 `BL` 和直接访问 BSRR 的 `STR`。

| 记录项 | -O0 | -O2 |
|---|---|---|
| bench_clock_hz | | |
| HAL 周期，三次 | | |
| BSRR 周期，三次 | | |
| HAL/BSRR 耗时比 | | |

## 本机编译结果

Arm Compiler 5.06 update 5，两个目标均为 0 错误、0 警告。板上步骤和 DWT 数据由实操填写。

| 字节 | -O0 | -O2 |
|---|---:|---:|
| Code | 1964 | 1512 |
| RO-data | 468 | 460 |
| RW-data | 28 | 28 |
| ZI-data | 1068 | 1068 |
| Flash 加载区域 | 2460 | 2000 |
| RAM 静态占用 | 1096 | 1096 |
