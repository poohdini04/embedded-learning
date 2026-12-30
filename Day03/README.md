# Day 03｜中断、临界区与软件实时性

[Day 03 学习笔记](docs/day3/notes.md)

## 四个实验工程

1. [实验一 · 中断优先级与嵌套](Exp01_IRQ_Priority/README.md)
2. [实验二 · 共享资源竞争与临界区](Exp02_Critical_Section/README.md)
3. [实验三 · ISR 事件投递](Exp03_ISR_Events/README.md)
4. [实验四 · DWT 性能测量](Exp04_DWT_Timing/README.md)

每个实验的 README 都链接到对应的 Keil 工程，并列出写代码的位置和验收步骤。

## 原始通用工程

在 Keil 打开 [Day03_IRQ_Lab.uvprojx](MDK-ARM/Day03_IRQ_Lab.uvprojx)，选择 `Day03_IRQ_Lab`。工程使用 STM32F411RETx、Arm Compiler 5、ST-Link/SWD 和 `-O0`。启动文件、HAL/CMSIS 和系统初始化通过相对路径复用仓库里的 Day 01 工程。

Build 后连接原来的 F411 板，手动 Download，再进入 Debug。运行到 `main()` 的循环后，Watch 里可以检查 `lab_ready` 是否为 1。用两个 IRQ 入口断点分别确认定时器能进入各自的处理函数。做时序测量时取消这些断点。

## 已配好的定时器

默认 HSI 为 16 MHz，两个定时器都由 APB1 的 16 MHz 定时器时钟驱动。预分频 `PSC = 15`，计数器步进为 1 µs。HAL 初始化使用 `NVIC_PRIORITYGROUP_4`，优先级数值越小，抢占优先级越高。

| 定时器 | 更新周期 | ARR | 抢占优先级 | IRQ 入口 |
|---|---:|---:|---:|---|
| TIM2 | 10 ms | 9999 | 5 | `TIM2_IRQHandler` |
| TIM3 | 1 ms | 999 | 5 | `TIM3_IRQHandler` |

可以从 [timers.c](Core/Src/timers.c) 核对配置。两路中断都经过 `HAL_TIM_IRQHandler()`，再进 `HAL_TIM_PeriodElapsedCallback()`。

## 你来实现的部分

1. 在 [main.c](Core/Src/main.c) 的回调里分别投递两路事件，在 `while (1)` 消费。先记下各自的已投递和已消费数量。为观察抢占，可以给 TIM2 的实验处理加入短暂、可控的负载，记录完成后把回调缩回到只投递事件。
2. 给共享计数做两版。第一版使用普通的读、改、写，第二版自行设计临界区。保持同一测试条件，比较结果，并解释 `volatile` 在这里能保证什么。
3. 参考 Day 01 启用 DWT，在 [timer_irq.c](Core/Src/timer_irq.c) 测量 ISR 周期。记录最长的 ISR 执行时间。实验报告另外记录中断响应延迟，并说明计时起点。

至少统计 1000 个事件或定时周期。记录两路事件的投递数、消费数、丢失情况、最坏时延和竞态原因。表中的周期是工程配置，上板读数由实验填写。
