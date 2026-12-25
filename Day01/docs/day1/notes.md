# Day 01｜Cortex-M4 启动、内存布局与 DWT

2026-12-25 · STM32F411RETx · Keil MDK-ARM

## 1. 总线和片上外设

- Cortex-M4 的 I-Code 接口用于从代码区取指令，D-Code 接口用于访问代码区的数据，System 接口用于访问 SRAM、GPIO 等地址区域。
- AHB 用于高性能片内传输，APB 常用于寄存器结构较简单的外围设备。总线矩阵把多个主设备连接到存储器和外设，并对多个主设备同时访问同一目标的请求进行仲裁。轮询是理解这类仲裁的一种方式。
- 下图包含部分 STM32F4 型号的 CCM、FSMC、以太网和 USB OTG HS。CCM 可作为内核直接访问的数据 RAM，FSMC 用于扩展外部存储器。核对 STM32F411 的外设和地址时以该型号的手册为准。
- STM32F411 的 USB OTG FS 是 USB 全速控制器，FS 的标称总线速率为 12 Mbit/s。OTG 支持设备和主机角色，实际用法取决于板级连接。

![STM32F4 系列总线矩阵示意](assets/stm32f4-bus-matrix.png)

## 2. 寄存器、异常和向量表

| 项目 | 当天记录 |
|---|---|
| R0–R12 | 通用寄存器 |
| SP | 栈指针。复位后使用 MSP，线程模式可以选择 MSP 或 PSP |
| LR、PC | LR 保存函数返回或异常返回信息，PC 跟踪指令执行位置 |
| xPSR | 由 APSR、IPSR 和 EPSR 三部分组成，分别对应运算标志、异常编号和执行状态 |
| CONTROL | 控制线程模式的权限和使用哪套栈 |
| PRIMASK | 置位后屏蔽可配置优先级的异常。NMI 可以继续响应 |
| VTOR | 指定异常和中断向量表的基址 |

![Cortex-M4 内核寄存器](assets/cortex-m4-registers.png)

向量表每项占 4 字节。复位时，第一项把 `__initial_sp` 装入 MSP，第二项给出 `Reset_Handler` 入口。复位向量最低位是 Thumb 标记，和 PC 对照时清掉这一位。表项地址等于向量表基址加偏移。外部 IRQ0 对应异常编号 16，偏移是 `0x40`。

MSP 让程序能从正确的位置压栈，PC 决定从哪里开始取指。初始 MSP 配错会让函数调用、压栈或异常处理访问错误地址。

![带批注的 Cortex-M4 向量表](assets/vector-table.png)

## 3. 从复位到 main

`startup_stm32f411xe.s` 预留栈和堆、建立向量表、提供弱定义的默认异常和中断处理函数，并向 C 运行时提供内存边界。

1. CPU 根据向量表进入 `Reset_Handler`。
2. 启动代码用 `LDR` 把 `SystemInit` 的入口装入 R0，再用 `BLX R0` 调用。BLX 会把返回信息写入 LR。
3. 返回后，启动代码把 `__main` 的入口装入 R0，通过 `BX R0` 跳转，LR 保持原值。
4. Arm C 运行时入口 `__main` 建立 C 运行环境，包括加载 `.data` 初值和清零 `.bss`，随后进入用户编写的 `main()`。

![从中断向量表到 main 的启动流程](assets/reset-to-main.png)

Bootloader 负责选择并启动应用固件。带 Bootloader 的应用通常有自己的向量表。引导程序启动应用时，需要读取应用的初始栈顶和复位入口。

### system_stm32f4xx.c

- 文件定义系统时钟常量、分频查表和 `SystemCoreClock`。当前工程的 `SystemInit()` 启用 FPU 访问权限。模板还提供按型号启用外部 SRAM/SDRAM 和设置 VTOR 的条件分支。
- SYSCLK 是当前选中的系统时钟，经过 AHB 分频后得到 HCLK。软件变量 `SystemCoreClock` 记录 HCLK 的频率，单位是 Hz。
- 当前库中，`SystemCoreClockUpdate()` 读取 RCC 寄存器并更新变量，`HAL_RCC_ClockConfig()` 配置时钟后也会更新。原笔记把 `HAL_RCC_GetHCLKFreq()` 列为更新途径，核对源码后确认它只返回当前的 `SystemCoreClock`。

## 4. Flash、SRAM 和 Map 文件

非零初始化的全局变量通常在 SRAM 的 `.data` 区运行，它的初值随 Flash 镜像保存。C 运行时在启动阶段加载初值，随后清零 `.bss`。只读常量一般在 Flash。栈保存函数调用和局部数据，堆用于动态分配。

![典型 Flash 和 SRAM 内存布局](assets/flash-sram-layout.png)

![不同变量类型常见的存放位置](assets/variable-placement.png)

Map 文件由链接器生成。可以通过它检查函数和变量的地址、段和区域的起始地址与大小，以及模块的 Flash 和 RAM 占用。Day 01 工程可用 `g_data`、`g_bss`、`g_const` 和 `local_var` 对照 Watch 与 Map。

FreeRTOS 在 Cortex-M4 上通常用 PSP 保存各任务的栈，任务切换时保存和恢复相应的 PSP。异常处理程序使用 MSP。

![MSP 和 PSP 的用途对照](assets/msp-psp.png)

## 5. DWT 与 GPIO 性能实验

DWT 是 Cortex-M4 的数据观察点与跟踪模块。`CYCCNT` 可以统计内核时钟周期。工程让 PA9 分别通过 `HAL_GPIO_WritePin()` 和直接写 `BSRR` 执行等量的拉低、拉高操作，再读取周期差。HAL 封装了底层访问，便于维护和移植。直接写寄存器能精确控制访问路径，要求理解寄存器行为。

本机已验证 `Day01_O0` 和 `Day01_O2` 都能构建，均为 0 错误、0 警告。真机的 MSP、PC、VTOR、变量地址和 DWT 周期数待记录。
